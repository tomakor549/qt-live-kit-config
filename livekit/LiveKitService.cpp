#include "LiveKitService.h"
#include "MediaCapture.h"

#include <QDebug>

LiveKitService::LiveKitService() {}

LiveKitService::~LiveKitService() { shutdown(); }

void LiveKitService::setAudioMuted(bool muted) {
    if (_media_capture) _media_capture->setAudioMuted(muted);
}

void LiveKitService::setVideoMuted(bool muted) {
    if (_media_capture) _media_capture->setVideoMuted(muted);
}

void LiveKitService::setVideoSubscribedCallback(LivekitRoomDelegate::VideoSubscribedCb cb) {
    _on_video_subscribed = std::move(cb);
}

void LiveKitService::setAudioSubscribedCallback(LivekitRoomDelegate::AudioSubscribedCb cb) {
    _on_audio_subscribed = std::move(cb);
}

void LiveKitService::setVideoUnsubscribedCallback(LivekitRoomDelegate::TrackRemovedCb cb) {
    _on_video_unsubscribed = std::move(cb);
}

void LiveKitService::setAudioUnsubscribedCallback(LivekitRoomDelegate::TrackRemovedCb cb) {
    _on_audio_unsubscribed = std::move(cb);
}

bool LiveKitService::connect(const std::string &url, const std::string &token,
                              MediaCapture::FrameCallback localPreviewCallback) {
    livekit::RoomOptions opts;
    opts.auto_subscribe = true;
    opts.dynacast = true;

    _delegate = std::make_unique<LivekitRoomDelegate>();
    _delegate->on_video_subscribed   = _on_video_subscribed;
    _delegate->on_audio_subscribed   = _on_audio_subscribed;
    _delegate->on_video_unsubscribed = _on_video_unsubscribed;
    _delegate->on_audio_unsubscribed = _on_audio_unsubscribed;

    _room.setDelegate(_delegate.get());

    if (!_room.Connect(url, token, opts)) {
        qCritical() << "Nie udało się połączyć z LiveKit";
        return false;
    }
    qDebug() << "Połączono z pokojem!";

    // Mikrofon → LiveKit
    auto audio_source = std::make_shared<livekit::AudioSource>(48000, 1, 10);
    auto audio_track =
        livekit::LocalAudioTrack::createLocalAudioTrack("audio", audio_source);
    livekit::TrackPublishOptions audio_opts;
    audio_opts.source = livekit::TrackSource::SOURCE_MICROPHONE;
    try {
        _room.localParticipant()->publishTrack(audio_track, audio_opts);
        qDebug() << "Opublikowano track audio";
    } catch (const std::exception &e) {
        qWarning() << "Błąd publikacji audio:" << e.what();
        return false;
    }

    // Kamera → LiveKit
    auto video_source = std::make_shared<livekit::VideoSource>(1280, 720);
    auto video_track =
        livekit::LocalVideoTrack::createLocalVideoTrack("camera", video_source);
    livekit::TrackPublishOptions video_opts;
    video_opts.source = livekit::TrackSource::SOURCE_CAMERA;
    try {
        _room.localParticipant()->publishTrack(video_track, video_opts);
        qDebug() << "Opublikowano track wideo";
    } catch (const std::exception &e) {
        qWarning() << "Błąd publikacji wideo:" << e.what();
        return false;
    }

    _media_capture = std::make_unique<MediaCapture>();
    _media_capture->start(audio_source, video_source, std::move(localPreviewCallback));

    return true;
}

void LiveKitService::shutdown() {
    if (_media_capture) {
        _media_capture->stop();
        _media_capture.reset();
    }
    // Resetowanie delegata zamyka wszystkie zdalne strumienie i czeka na wątki
    _delegate.reset();
    livekit::shutdown();
}
