#pragma once

#include <atomic>
#include <functional>
#include <memory>
#include <thread>
#include <livekit/livekit.h>

class MediaGenerator {
public:
    using FrameCallback = std::function<void(const livekit::VideoFrame &)>;

    ~MediaGenerator();

    void start(std::shared_ptr<livekit::AudioSource> audioSource,
               std::shared_ptr<livekit::VideoSource> videoSource1,
               std::shared_ptr<livekit::VideoSource> videoSource2,
               FrameCallback localPreviewCallback = nullptr);
    void stop();

private:
    std::atomic<bool> m_running{false};
    std::thread m_audioThread;
    std::thread m_videoThread1;
    std::thread m_videoThread2;

    static void audioThread(std::shared_ptr<livekit::AudioSource> audioSource,
                            std::atomic<bool> &running);
    static void videoThread(std::shared_ptr<livekit::VideoSource> videoSource,
                            std::atomic<bool> &running,
                            uint8_t hueShift,
                            FrameCallback callback);
};
