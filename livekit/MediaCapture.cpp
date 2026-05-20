#include "MediaCapture.h"

#include <QDebug>
#include <QVideoFrame>

#include <cstring>

MediaCapture::MediaCapture(QObject *parent) : QObject(parent) {}

MediaCapture::~MediaCapture() {
    stop();
}

void MediaCapture::start(std::shared_ptr<livekit::AudioSource> audioSource,
                         std::shared_ptr<livekit::VideoSource> videoSource,
                         FrameCallback localPreviewCallback) {
    _livekit_audio_source   = std::move(audioSource);
    _livekit_video_source   = std::move(videoSource);
    _local_preview_callback = std::move(localPreviewCallback);
    _running = true;

    // ---- Kamera ----
    const QCameraDevice cam_dev = QMediaDevices::defaultVideoInput();
    if (!cam_dev.isNull()) {
        _camera    = new QCamera(cam_dev, this);
        _video_sink = new QVideoSink(this);

        _capture_session.setCamera(_camera);
        _capture_session.setVideoSink(_video_sink);

        // DirectConnection — przetwarzamy klatkę natychmiast w wątku kamery
        connect(_video_sink, &QVideoSink::videoFrameChanged,
                this, &MediaCapture::onVideoFrameChanged,
                Qt::DirectConnection);

        _camera->start();
        qDebug() << "Kamera uruchomiona:" << cam_dev.description();
    } else {
        qWarning() << "Nie znaleziono kamery";
    }

    // ---- Mikrofon ----
    const QAudioDevice input_dev = QMediaDevices::defaultAudioInput();
    if (!input_dev.isNull()) {
        QAudioFormat fmt;
        fmt.setSampleRate(48000);
        fmt.setChannelCount(1);
        fmt.setSampleFormat(QAudioFormat::Int16);

        _audio_source = new QAudioSource(input_dev, fmt, this);
        _audio_device = _audio_source->start();

        _audio_timer = new QTimer(this);
        connect(_audio_timer, &QTimer::timeout,
                this, &MediaCapture::readAudioChunk);
        _audio_timer->start(10); // 10 ms

        qDebug() << "Mikrofon uruchomiony:" << input_dev.description();
    } else {
        qWarning() << "Nie znaleziono urządzenia audio";
    }
}

void MediaCapture::stop() {
    if (!_running) return;
    _running = false;

    if (_audio_timer) _audio_timer->stop();
    if (_audio_source) _audio_source->stop();

    _capture_session.setCamera(nullptr);
    _capture_session.setVideoSink(nullptr);
    if (_camera) _camera->stop();

    _livekit_audio_source.reset();
    _livekit_video_source.reset();
}

// Wywoływane w wątku kamery (DirectConnection)
void MediaCapture::onVideoFrameChanged(const QVideoFrame &frame) {
    if (!_running || !frame.isValid()) return;

    // Konwertuj do RGBA przez QImage
    const QImage img = frame.toImage().convertToFormat(QImage::Format_RGBA8888);
    if (img.isNull()) return;

    auto livekit_frame = livekit::VideoFrame::create(
        img.width(), img.height(), livekit::VideoBufferType::RGBA);

    std::memcpy(livekit_frame.data(), img.constBits(),
                static_cast<std::size_t>(img.sizeInBytes()));

    // Podgląd lokalny zawsze — użytkownik widzi siebie niezależnie od wyciszenia
    if (_local_preview_callback)
        _local_preview_callback(livekit_frame);

    // Wyślij do LiveKit tylko gdy wideo nie jest wyciszone
    if (!_video_muted.load(std::memory_order_relaxed) && _livekit_video_source)
        _livekit_video_source->captureFrame(livekit_frame);
}

// Wywoływane przez QTimer co 10 ms na wątku głównym
void MediaCapture::readAudioChunk() {
    if (!_running || !_audio_device || !_livekit_audio_source) return;

    constexpr int     sample_rate      = 48000;
    constexpr int     channels         = 1;
    constexpr int     samples_per_chunk = sample_rate / 100;  // 480 próbek = 10 ms
    constexpr qint64  bytes_needed     = samples_per_chunk * channels * sizeof(int16_t);

    if (_audio_device->bytesAvailable() < bytes_needed) return;

    const QByteArray data = _audio_device->read(bytes_needed);
    if (data.size() < static_cast<int>(bytes_needed)) return;

    // Odczytaj i wyrzuć dane gdy mikrofon jest wyciszony (opróżnij bufor)
    if (_audio_muted) return;

    const auto *samples = reinterpret_cast<const int16_t *>(data.constData());
    const std::vector<int16_t> buffer(samples, samples + samples_per_chunk);

    livekit::AudioFrame audio_frame(buffer, sample_rate, channels, samples_per_chunk);
    _livekit_audio_source->captureFrame(audio_frame);
}
