#pragma once

#include "LivekitRoomDelegate.h"
#include "MediaGenerator.h"
#include "MediaReceivers.h"

#include <memory>
#include <string>
#include <livekit/livekit.h>

class LiveKitService {
public:
    LiveKitService();
    ~LiveKitService();

    bool connect(const std::string &url, const std::string &token,
                 MediaGenerator::FrameCallback localPreviewCallback = nullptr);
    void shutdown();

    VideoFrameReceiver *videoReceiver()  const { return m_videoReceiver; }
    VideoFrameReceiver *videoReceiver2() const { return m_videoReceiver2; }
    AudioFrameReceiver *audioReceiver()  const { return m_audioReceiver; }

private:
    livekit::Room m_room;
    std::unique_ptr<LivekitRoomDelegate> m_delegate;
    VideoFrameReceiver *m_videoReceiver  = nullptr;
    VideoFrameReceiver *m_videoReceiver2 = nullptr;
    AudioFrameReceiver *m_audioReceiver  = nullptr;
    MediaGenerator m_mediaGenerator;
};
