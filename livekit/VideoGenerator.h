#pragma once

#include <atomic>
#include <memory>
#include <livekit/livekit.h>

void generateVideoThread(std::shared_ptr<livekit::VideoSource> videoSource,
                         std::atomic<bool> &running);
