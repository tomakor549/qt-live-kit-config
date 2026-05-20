#include "VideoSurface.h"

#include <QDebug>
#include <QMetaObject>
#include <QMutexLocker>

// ---------------------------------------------------------------------------
// GlobalVideoProvider
// ---------------------------------------------------------------------------

GlobalVideoProvider::GlobalVideoProvider()
    : QQuickImageProvider(QQuickImageProvider::Image)
{}

void GlobalVideoProvider::updateFrame(const QString &key, QImage image) {
    QMutexLocker lock(&_mutex);
    _frames[key] = std::move(image);
}

void GlobalVideoProvider::removeFrame(const QString &key) {
    QMutexLocker lock(&_mutex);
    _frames.remove(key);
}

QImage GlobalVideoProvider::requestImage(const QString &id, QSize *size,
                                         const QSize &requestedSize) {
    // id = "<klucz>/<frameId>" — wyodrębniamy klucz przed pierwszym '/'
    const QString key = id.section(QLatin1Char('/'), 0, 0);
    QMutexLocker lock(&_mutex);
    const QImage img = _frames.value(key);
    if (size)
        *size = img.size();
    if (!requestedSize.isEmpty() && !img.isNull())
        return img.scaled(requestedSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    return img;
}

// ---------------------------------------------------------------------------
// VideoSurface
// ---------------------------------------------------------------------------

VideoSurface::VideoSurface(GlobalVideoProvider *provider, const QString &key,
                           QObject *parent)
    : QObject(parent)
    , _provider(provider)
    , _key(key)
{}

QString VideoSurface::source() const {
    if (_frame_id == 0)
        return QString();
    return QStringLiteral("image://lk/") + _key + QLatin1Char('/')
           + QString::number(_frame_id);
}

void VideoSurface::processFrame(const livekit::VideoFrame &frame) {
    try {
        const livekit::VideoFrame *f = &frame;
        livekit::VideoFrame converted;
        if (f->type() != livekit::VideoBufferType::RGBA) {
            converted = f->convert(livekit::VideoBufferType::RGBA);
            f = &converted;
        }

        QImage img(f->data(), f->width(), f->height(),
                   f->width() * 4, QImage::Format_RGBA8888);
        _provider->updateFrame(_key, img.copy());

    } catch (const std::exception &e) {
        qWarning() << "VideoSurface: konwersja ramki nie powiodła się:" << e.what();
        return;
    }

    // Powiadomienie QML musi nastąpić z głównego wątku
    QMetaObject::invokeMethod(this, [this]() {
        ++_frame_id;
        emit frameReady();
    }, Qt::QueuedConnection);
}

void VideoSurface::onNewFrame(const livekit::VideoFrameEvent &event) {
    processFrame(event.frame);
}

void VideoSurface::onLocalFrame(const livekit::VideoFrame &frame) {
    processFrame(frame);
}
