#pragma once

#include "MediaReceivers.h"

#include <QMap>
#include <QThread>
#include <livekit/livekit.h>
#include <livekit/remote_audio_track.h>
#include <livekit/remote_video_track.h>

class LivekitRoomDelegate : public livekit::RoomDelegate {
private:
    QMap<QString, std::shared_ptr<livekit::VideoStream>> _video_streams;
    QMap<QString, QThread *> _video_threads;

    QMap<QString, std::shared_ptr<livekit::AudioStream>> _audio_streams;
    QMap<QString, QThread *> _audio_threads;

public:
    VideoFrameReceiver *videoReceiver  = nullptr;
    VideoFrameReceiver *videoReceiver2 = nullptr;
    AudioFrameReceiver *audioReceiver  = nullptr;

    void onTrackSubscribed(livekit::Room &room,
                           const livekit::TrackSubscribedEvent &event) override;

    void onTrackUnsubscribed(livekit::Room &room,
                             const livekit::TrackUnsubscribedEvent &event) override;
};
