#include "LivekitRoomDelegate.h"

#include <QCoreApplication>
#include <qdebug.h>

LivekitRoomDelegate::~LivekitRoomDelegate() {
    // Najpierw zamknij strumienie — wątki odczytu zakończą pętlę
    for (auto &s : std::as_const(_video_streams)) s->close();
    for (auto &s : std::as_const(_audio_streams)) s->close();
    // Potem poczekaj na zakończenie wątków
    for (auto *t : std::as_const(_video_threads)) { t->wait(2000); delete t; }
    for (auto *t : std::as_const(_audio_threads)) { t->wait(2000); delete t; }
}

void LivekitRoomDelegate::onTrackSubscribed(livekit::Room &room,
                                             const livekit::TrackSubscribedEvent &event) {
    const QString identity = QString::fromStdString(event.participant->identity());
    auto remote_track = event.publication->track();
    const QString sid = QString::fromStdString(remote_track->sid());

    qDebug() << "Track zasubskrybowany od:" << identity << "| sid:" << sid;

    if (remote_track->kind() == livekit::TrackKind::KIND_VIDEO) {
        auto video_track =
            std::static_pointer_cast<livekit::RemoteVideoTrack>(remote_track);
        auto stream = livekit::VideoStream::fromTrack(video_track, {});

        // Receiver przekazywany do ViewModelu przez callback; ViewModel przejmuje własność
        auto *receiver = new VideoFrameReceiver();
        auto *thread = QThread::create([stream, receiver]() {
            livekit::VideoFrameEvent frame;
            while (stream->read(frame))
                emit receiver->newVideoFrame(frame);
        });
        thread->start();
        _video_streams[sid] = stream;
        _video_threads[sid] = thread;

        if (on_video_subscribed) {
            QMetaObject::invokeMethod(QCoreApplication::instance(),
                [cb = on_video_subscribed, identity, sid, receiver]() {
                    cb(identity, sid, receiver);
                }, Qt::QueuedConnection);
        }
    }

    if (remote_track->kind() == livekit::TrackKind::KIND_AUDIO) {
        auto audio_track =
            std::static_pointer_cast<livekit::RemoteAudioTrack>(remote_track);
        auto stream = livekit::AudioStream::fromTrack(audio_track, {});

        auto *receiver = new AudioFrameReceiver();
        auto *thread = QThread::create([stream, receiver]() {
            livekit::AudioFrameEvent frame;
            while (stream->read(frame))
                emit receiver->newAudioFrame(frame);
        });
        thread->start();
        _audio_streams[sid] = stream;
        _audio_threads[sid] = thread;

        if (on_audio_subscribed) {
            QMetaObject::invokeMethod(QCoreApplication::instance(),
                [cb = on_audio_subscribed, identity, sid, receiver]() {
                    cb(identity, sid, receiver);
                }, Qt::QueuedConnection);
        }
    }
}

void LivekitRoomDelegate::onTrackUnsubscribed(livekit::Room &room,
                                               const livekit::TrackUnsubscribedEvent &event) {
    const QString sid = QString::fromStdString(event.publication->track()->sid());
    qDebug() << "Track odłączony:" << sid;

    if (_video_streams.contains(sid)) {
        _video_streams[sid]->close();
        _video_streams.remove(sid);
        if (_video_threads.contains(sid)) {
            _video_threads[sid]->wait(2000);
            delete _video_threads.take(sid);
        }
        if (on_video_unsubscribed) {
            QMetaObject::invokeMethod(QCoreApplication::instance(),
                [cb = on_video_unsubscribed, sid]() { cb(sid); },
                Qt::QueuedConnection);
        }
    }

    if (_audio_streams.contains(sid)) {
        _audio_streams[sid]->close();
        _audio_streams.remove(sid);
        if (_audio_threads.contains(sid)) {
            _audio_threads[sid]->wait(2000);
            delete _audio_threads.take(sid);
        }
        if (on_audio_unsubscribed) {
            QMetaObject::invokeMethod(QCoreApplication::instance(),
                [cb = on_audio_unsubscribed, sid]() { cb(sid); },
                Qt::QueuedConnection);
        }
    }
}
