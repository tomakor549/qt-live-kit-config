#include "VideoGenerator.h"

#include <chrono>
#include <thread>

void generateVideoThread(std::shared_ptr<livekit::VideoSource> videoSource,
                         std::atomic<bool> &running) {
    const int width = 1280;
    const int height = 720;
    const int fps = 30;
    int frame_count = 0;

    while (running) {
        auto frame = livekit::VideoFrame::create(width, height,
                                                 livekit::VideoBufferType::RGBA);

        uint8_t hue = static_cast<uint8_t>((frame_count * 2) % 256);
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

        videoSource->captureFrame(frame);
        frame_count++;

        std::this_thread::sleep_for(std::chrono::milliseconds(1000 / fps));
    }
}
