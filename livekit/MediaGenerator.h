#pragma once

#include <atomic>
#include <memory>
#include <thread>
#include <livekit/livekit.h>

class MediaGenerator {
public:
    ~MediaGenerator();

    void start(std::shared_ptr<livekit::AudioSource> audioSource,
               std::shared_ptr<livekit::VideoSource> videoSource);
    void stop();

private:
    std::atomic<bool> m_running{false};
    std::thread m_audioThread;
    std::thread m_videoThread;

    static void audioThread(std::shared_ptr<livekit::AudioSource> audioSource,
                            std::atomic<bool> &running);
    static void videoThread(std::shared_ptr<livekit::VideoSource> videoSource,
                            std::atomic<bool> &running);
};
