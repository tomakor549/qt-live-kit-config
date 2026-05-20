#include "MediaGenerator.h"

#include <chrono>
#include <cmath>
#include <thread>
#include <vector>

MediaGenerator::~MediaGenerator() {
    stop();
}

void MediaGenerator::start(std::shared_ptr<livekit::AudioSource> audioSource,
                           std::shared_ptr<livekit::VideoSource> videoSource1,
                           std::shared_ptr<livekit::VideoSource> videoSource2,
                           FrameCallback localPreviewCallback) {
    m_running = true;
    m_audioThread  = std::thread(&MediaGenerator::audioThread, audioSource, std::ref(m_running));
    m_videoThread1 = std::thread(&MediaGenerator::videoThread, videoSource1, std::ref(m_running), uint8_t{0}, localPreviewCallback);
    m_videoThread2 = std::thread(&MediaGenerator::videoThread, videoSource2, std::ref(m_running), uint8_t{128}, FrameCallback{});
}

void MediaGenerator::stop() {
    if (!m_running.exchange(false))
        return;

    if (m_audioThread.joinable())
        m_audioThread.join();
    if (m_videoThread1.joinable())
        m_videoThread1.join();
    if (m_videoThread2.joinable())
        m_videoThread2.join();
}

void MediaGenerator::audioThread(std::shared_ptr<livekit::AudioSource> audioSource,
                                 std::atomic<bool> &running) {
    const int sample_rate = 48000;
    const int channels = 1;
    const int samples_per_10ms = sample_rate / 100;
    const double frequency = 440.0;

    std::vector<int16_t> buffer(samples_per_10ms * channels);
    size_t sample_index = 0;

    while (running) {
        for (int i = 0; i < samples_per_10ms; ++i) {
            double t = static_cast<double>(sample_index++) / sample_rate;
            double sample = std::sin(2.0 * M_PI * frequency * t);
            buffer[i] = static_cast<int16_t>(sample * 16000.0);
        }

        livekit::AudioFrame frame(buffer, sample_rate, channels, samples_per_10ms);
        audioSource->captureFrame(frame);

        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
}

void MediaGenerator::videoThread(std::shared_ptr<livekit::VideoSource> videoSource,
                                 std::atomic<bool> &running,
                                 uint8_t hueShift,
                                 FrameCallback callback) {
    const int width = 1280;
    const int height = 720;
    const int fps = 30;
    int frame_count = 0;

    while (running) {
        auto frame = livekit::VideoFrame::create(width, height,
                                                 livekit::VideoBufferType::RGBA);

        uint8_t hue = static_cast<uint8_t>(((frame_count * 2) + hueShift) % 256);
        uint8_t *buffer = frame.data();

        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                int idx = (y * width + x) * 4;
                buffer[idx + 0] = static_cast<uint8_t>((x * 255) / width);
                buffer[idx + 1] = static_cast<uint8_t>((y * 255) / height);
                buffer[idx + 2] = hue;
                buffer[idx + 3] = 255;
            }
        }

        if (callback)
            callback(frame);

        videoSource->captureFrame(frame);
        frame_count++;

        std::this_thread::sleep_for(std::chrono::milliseconds(1000 / fps));
    }
}
