#include "VideoSurface.h"

#include <QDebug>
#include <QMetaObject>
#include <QMutexLocker>

// ---------------------------------------------------------------------------
// VideoFrameProvider
// ---------------------------------------------------------------------------

VideoFrameProvider::VideoFrameProvider()
    : QQuickImageProvider(QQuickImageProvider::Image)
{}

void VideoFrameProvider::updateFrame(QImage image) {
    QMutexLocker lock(&m_mutex);
    m_image = std::move(image);
}

QImage VideoFrameProvider::requestImage(const QString & /*id*/, QSize *size,
                                        const QSize &requestedSize) {
    QMutexLocker lock(&m_mutex);
    if (size)
        *size = m_image.size();
    if (!requestedSize.isEmpty() && !m_image.isNull())
        return m_image.scaled(requestedSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    return m_image;
}

// ---------------------------------------------------------------------------
// VideoSurface
// ---------------------------------------------------------------------------

VideoSurface::VideoSurface(VideoFrameProvider *provider, QObject *parent)
    : QObject(parent)
    , m_provider(provider)
{}

void VideoSurface::onNewFrame(const livekit::VideoFrameEvent &event) {
    // Działa w wątku roboczym — konwertujemy ramkę do RGBA i wrzucamy do providera.
    try {
        const livekit::VideoFrame *f = &event.frame;
        livekit::VideoFrame converted;
        if (f->type() != livekit::VideoBufferType::RGBA) {
            converted = f->convert(livekit::VideoBufferType::RGBA);
            f = &converted;
        }

        // Budujemy QImage (kopia danych, bo VideoFrame jest właścicielem bufora)
        QImage img(f->data(), f->width(), f->height(),
                   f->width() * 4, QImage::Format_RGBA8888);
        m_provider->updateFrame(img.copy());

    } catch (const std::exception &e) {
        qWarning() << "VideoSurface: konwersja ramki nie powiodła się:" << e.what();
        return;
    }

    // Powiadomienie QML musi nastąpić z głównego wątku
    QMetaObject::invokeMethod(this, [this]() {
        ++m_frameId;
        emit frameReady();
    }, Qt::QueuedConnection);
}

void VideoSurface::onLocalFrame(const livekit::VideoFrame &frame) {
    try {
        const livekit::VideoFrame *f = &frame;
        livekit::VideoFrame converted;
        if (f->type() != livekit::VideoBufferType::RGBA) {
            converted = f->convert(livekit::VideoBufferType::RGBA);
            f = &converted;
        }

        QImage img(f->data(), f->width(), f->height(),
                   f->width() * 4, QImage::Format_RGBA8888);
        m_provider->updateFrame(img.copy());

    } catch (const std::exception &e) {
        qWarning() << "VideoSurface: konwersja lokalnej ramki nie powiodła się:" << e.what();
        return;
    }

    QMetaObject::invokeMethod(this, [this]() {
        ++m_frameId;
        emit frameReady();
    }, Qt::QueuedConnection);
}
