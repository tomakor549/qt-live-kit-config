#include "AudioGenerator.h"

#include <chrono>
#include <cmath>
#include <thread>
#include <vector>

void generateAudioThread(std::shared_ptr<livekit::AudioSource> audioSource,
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
