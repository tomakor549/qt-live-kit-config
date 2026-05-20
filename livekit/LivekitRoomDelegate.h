#pragma once

#include "MediaReceivers.h"

#include <QMap>
#include <QThread>
#include <functional>
#include <livekit/livekit.h>
#include <livekit/remote_audio_track.h>
#include <livekit/remote_video_track.h>

class LivekitRoomDelegate : public livekit::RoomDelegate {
public:
    using VideoSubscribedCb = std::function<void(const QString &identity,
                                                  const QString &sid,
                                                  VideoFrameReceiver *)>;
    using AudioSubscribedCb = std::function<void(const QString &identity,
                                                  const QString &sid,
                                                  AudioFrameReceiver *)>;
    using TrackRemovedCb    = std::function<void(const QString &sid)>;

    VideoSubscribedCb on_video_subscribed;
    AudioSubscribedCb on_audio_subscribed;
    TrackRemovedCb    on_video_unsubscribed;
    TrackRemovedCb    on_audio_unsubscribed;

    ~LivekitRoomDelegate() override;

private:
    QMap<QString, std::shared_ptr<livekit::VideoStream>> _video_streams;
    QMap<QString, QThread *> _video_threads;

    QMap<QString, std::shared_ptr<livekit::AudioStream>> _audio_streams;
    QMap<QString, QThread *> _audio_threads;

    void onTrackSubscribed(livekit::Room &room,
                           const livekit::TrackSubscribedEvent &event) override;

    void onTrackUnsubscribed(livekit::Room &room,
                             const livekit::TrackUnsubscribedEvent &event) override;
};
