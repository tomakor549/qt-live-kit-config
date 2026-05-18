#pragma once

#include "LivekitRoomDelegate.h"
#include "MediaReceivers.h"

#include <atomic>
#include <memory>
#include <string>
#include <thread>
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
    std::atomic<bool> m_running{false};
    livekit::Room m_room;
    std::unique_ptr<LivekitRoomDelegate> m_delegate;
    VideoFrameReceiver *m_videoReceiver = nullptr;
    AudioFrameReceiver *m_audioReceiver = nullptr;
    std::thread m_audioThread;
    std::thread m_videoThread;
};
