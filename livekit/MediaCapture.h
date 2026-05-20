#pragma once

#include <QAudioFormat>
#include <QAudioSource>
#include <QCamera>
#include <QMediaCaptureSession>
#include <QMediaDevices>
#include <QObject>
#include <QTimer>
#include <QVideoSink>

#include <functional>
#include <livekit/livekit.h>

// Przechwytuje obraz z kamery i dźwięk z mikrofonu,
// a następnie przesyła klatki do LiveKit oraz opcjonalnie
// wywołuje callback podglądu lokalnego.
class MediaCapture : public QObject {
    Q_OBJECT

public:
    using FrameCallback = std::function<void(const livekit::VideoFrame &)>;

    explicit MediaCapture(QObject *parent = nullptr);
    ~MediaCapture() override;

    void start(std::shared_ptr<livekit::AudioSource> audioSource,
               std::shared_ptr<livekit::VideoSource> videoSource,
               FrameCallback localPreviewCallback = nullptr);
    void stop();

private slots:
    void onVideoFrameChanged(const QVideoFrame &frame);
    void readAudioChunk();

private:
    QMediaCaptureSession _capture_session;
    QCamera             *_camera        = nullptr;
    QVideoSink          *_video_sink    = nullptr;
    QAudioSource        *_audio_source  = nullptr;
    QIODevice           *_audio_device  = nullptr;
    QTimer              *_audio_timer   = nullptr;

    std::shared_ptr<livekit::AudioSource> _livekit_audio_source;
    std::shared_ptr<livekit::VideoSource> _livekit_video_source;
    FrameCallback _local_preview_callback;

    bool _running = false;
};
