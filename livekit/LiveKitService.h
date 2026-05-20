#pragma once

#include "LivekitRoomDelegate.h"
#include "MediaCapture.h"

#include <livekit/livekit.h>
#include <memory>
#include <string>

class LiveKitService {
public:
    LiveKitService();
    ~LiveKitService();

    void setVideoSubscribedCallback(LivekitRoomDelegate::VideoSubscribedCb cb);
    void setAudioSubscribedCallback(LivekitRoomDelegate::AudioSubscribedCb cb);
    void setVideoUnsubscribedCallback(LivekitRoomDelegate::TrackRemovedCb cb);
    void setAudioUnsubscribedCallback(LivekitRoomDelegate::TrackRemovedCb cb);

    bool connect(const std::string &url, const std::string &token,
                 MediaCapture::FrameCallback localPreviewCallback = nullptr);
    void shutdown();

    void setAudioMuted(bool muted);
    void setVideoMuted(bool muted);

private:
    livekit::Room _room;
    std::unique_ptr<LivekitRoomDelegate> _delegate;
    std::unique_ptr<MediaCapture> _media_capture;

    LivekitRoomDelegate::VideoSubscribedCb _on_video_subscribed;
    LivekitRoomDelegate::AudioSubscribedCb _on_audio_subscribed;
    LivekitRoomDelegate::TrackRemovedCb    _on_video_unsubscribed;
    LivekitRoomDelegate::TrackRemovedCb    _on_audio_unsubscribed;
};
