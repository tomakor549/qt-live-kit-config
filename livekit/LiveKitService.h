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

    bool connect(const std::string &url, const std::string &token);
    void shutdown();

    VideoFrameReceiver *videoReceiver() const { return m_videoReceiver; }
    AudioFrameReceiver *audioReceiver() const { return m_audioReceiver; }

private:
    livekit::Room m_room;
    std::unique_ptr<LivekitRoomDelegate> m_delegate;
    VideoFrameReceiver *m_videoReceiver = nullptr;
    AudioFrameReceiver *m_audioReceiver = nullptr;
    MediaGenerator m_mediaGenerator;
};
