#include "VideoSurface.h"

#include <QDebug>
#include <QMetaObject>

// ---------------------------------------------------------------------------
// VideoSurface
// ---------------------------------------------------------------------------

VideoSurface::VideoSurface(QObject *parent)
    : QObject(parent)
{}

void VideoSurface::setSink(QVideoSink *sink) { _sink = sink; }

bool VideoSurface::hasFrame() const { return _has_frame; }

void VideoSurface::processFrame(const livekit::VideoFrame &frame) {
    QVideoFrame videoFrame;
    try {
        const livekit::VideoFrame *f = &frame;
        livekit::VideoFrame converted;
        if (f->type() != livekit::VideoBufferType::RGBA) {
            converted = f->convert(livekit::VideoBufferType::RGBA);
            f = &converted;
        }

        QVideoFrameFormat format(QSize(f->width(), f->height()),
                                 QVideoFrameFormat::Format_RGBA8888);
        videoFrame = QVideoFrame(format);
        if (videoFrame.map(QVideoFrame::WriteOnly)) {
            memcpy(videoFrame.bits(0), f->data(),
                   static_cast<size_t>(f->width()) * f->height() * 4);
            videoFrame.unmap();
        }
    } catch (const std::exception &e) {
        qWarning() << "VideoSurface: konwersja ramki nie powiodła się:" << e.what();
        return;
    }

    if (!_sink)
        return;
    // QVideoSink::setVideoFrame jest bezpieczne z dowolnego wątku
    _sink->setVideoFrame(videoFrame);

    if (!_has_frame) {
        QMetaObject::invokeMethod(this, [this]() {
            _has_frame = true;
            emit hasFrameChanged();
        }, Qt::QueuedConnection);
    }
}

void VideoSurface::onNewFrame(const livekit::VideoFrameEvent &event) {
    processFrame(event.frame);
}

void VideoSurface::onLocalFrame(const livekit::VideoFrame &frame) {
    processFrame(frame);
}
