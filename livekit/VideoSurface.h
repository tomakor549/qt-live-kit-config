#pragma once

#include <QObject>
#include <QVideoFrame>
#include <QVideoFrameFormat>
#include <QVideoSink>
#include <livekit/livekit.h>

/**
 * Reprezentuje jeden strumień wideo (lokalny lub zdalny).
 * Eksponowany do QML; właściwość "videoSink" podłączana do VideoOutput.
 */
class VideoSurface : public QObject {
    Q_OBJECT
    Q_PROPERTY(bool hasFrame READ hasFrame NOTIFY hasFrameChanged)

public:
    explicit VideoSurface(QObject *parent = nullptr);

    bool hasFrame() const;

    // Wywoływane z QML po stworzeniu VideoOutput:
    // Component.onCompleted: surface.setSink(output.videoSink)
    Q_INVOKABLE void setSink(QVideoSink *sink);

    // Wywoływane z wątku roboczego (strumień LiveKit)
    void onNewFrame(const livekit::VideoFrameEvent &event);

    // Wywoływane z wątku kamery (lokalny podgląd)
    void onLocalFrame(const livekit::VideoFrame &frame);

signals:
    void hasFrameChanged();

private:
    void processFrame(const livekit::VideoFrame &frame);

    QVideoSink *_sink = nullptr;
    bool _has_frame = false;
};
