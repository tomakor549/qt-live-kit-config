#pragma once

#include <QImage>
#include <QMutex>
#include <QObject>
#include <QQuickImageProvider>
#include <livekit/livekit.h>

// Dostarcza QImage do QML przez image://livekit/<frameId>
class VideoFrameProvider : public QQuickImageProvider {
public:
    VideoFrameProvider();
    void updateFrame(QImage image);
    QImage requestImage(const QString &id, QSize *size, const QSize &requestedSize) override;

private:
    QMutex m_mutex;
    QImage m_image;
};

// Obiekt eksponowany do QML; nasłuchuje nowych ramek wideo z LiveKit
class VideoSurface : public QObject {
    Q_OBJECT
    Q_PROPERTY(int frameId READ frameId NOTIFY frameReady)

public:
    explicit VideoSurface(VideoFrameProvider *provider, QObject *parent = nullptr);

    int frameId() const { return m_frameId; }

    // Wywoływane z wątku roboczego (Qt::DirectConnection)
    void onNewFrame(const livekit::VideoFrameEvent &event);

    // Wywoływane bezpośrednio z MediaGenerator dla lokalnego podglądu
    void onLocalFrame(const livekit::VideoFrame &frame);

signals:
    void frameReady();

private:
    VideoFrameProvider *m_provider;
    int m_frameId = 0;
};
