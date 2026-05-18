#pragma once

#include <QObject>
#include <livekit/livekit.h>

class VideoFrameReceiver : public QObject {
    Q_OBJECT
public:
    explicit VideoFrameReceiver(QObject *parent = nullptr) : QObject(parent) {}

signals:
    void newVideoFrame(const livekit::VideoFrameEvent &frame);
};

class AudioFrameReceiver : public QObject {
    Q_OBJECT
public:
    explicit AudioFrameReceiver(QObject *parent = nullptr) : QObject(parent) {}

signals:
    void newAudioFrame(const livekit::AudioFrameEvent &frame);
};
