#pragma once

#include <atomic>
#include <memory>
#include <livekit/livekit.h>

void generateAudioThread(std::shared_ptr<livekit::AudioSource> audioSource,
                         std::atomic<bool> &running);
