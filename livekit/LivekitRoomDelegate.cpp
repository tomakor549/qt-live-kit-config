#include "LivekitRoomDelegate.h"

#include <qdebug.h>

void LivekitRoomDelegate::onTrackSubscribed(livekit::Room &room,
                                            const livekit::TrackSubscribedEvent &event) {
    qDebug() << "Zasubskrybowano track od:"
             << QString::fromStdString(event.participant->identity());

    auto remoteTrack = event.publication->track();
    QString sid = QString::fromStdString(remoteTrack->sid());

    if (remoteTrack->kind() == livekit::TrackKind::KIND_VIDEO) {
        auto videoTrack =
            std::static_pointer_cast<livekit::RemoteVideoTrack>(remoteTrack);
        auto stream = livekit::VideoStream::fromTrack(videoTrack, {});

        // Route: 1st subscribed video → videoReceiver, 2nd → videoReceiver2
        VideoFrameReceiver *receiver =
            (_video_streams.isEmpty()) ? videoReceiver : videoReceiver2;

        auto thread = QThread::create([stream, receiver]() {
            livekit::VideoFrameEvent frame;
            while (stream->read(frame)) {
                if (receiver)
                    emit receiver->newVideoFrame(frame);
            }
        });

        thread->start();
        _video_streams[sid] = stream;
        _video_threads[sid] = thread;
    }

    if (remoteTrack->kind() == livekit::TrackKind::KIND_AUDIO) {
        auto audioTrack =
            std::static_pointer_cast<livekit::RemoteAudioTrack>(remoteTrack);
        auto stream = livekit::AudioStream::fromTrack(audioTrack, {});

        auto thread = QThread::create([stream, receiver = audioReceiver]() {
            livekit::AudioFrameEvent frame;
            while (stream->read(frame)) {
                if (receiver)
                    emit receiver->newAudioFrame(frame);
            }
        });

        thread->start();
        _audio_streams[sid] = stream;
        _audio_threads[sid] = thread;
    }
}

void LivekitRoomDelegate::onTrackUnsubscribed(livekit::Room &room,
                                              const livekit::TrackUnsubscribedEvent &event) {
    QString sid = QString::fromStdString(event.publication->track()->sid());
    qDebug() << "Track odłączony:" << sid;

    if (_video_streams.contains(sid)) {
        _video_streams[sid]->close();
        _video_streams.remove(sid);
    }
    if (_video_threads.contains(sid)) {
        _video_threads[sid]->quit();
        _video_threads[sid]->wait(1000);
        delete _video_threads.take(sid);
    }

    if (_audio_streams.contains(sid)) {
        _audio_streams[sid]->close();
        _audio_streams.remove(sid);
    }
    if (_audio_threads.contains(sid)) {
        _audio_threads[sid]->quit();
        _audio_threads[sid]->wait(1000);
        delete _audio_threads.take(sid);
    }
}
