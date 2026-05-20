#pragma once

#include <QHash>
#include <QImage>
#include <QMutex>
#include <QObject>
#include <QQuickImageProvider>
#include <QString>
#include <livekit/livekit.h>

/**
 * Jeden współdzielony image provider dla wszystkich strumieni wideo.
 * Rejestrowany w QQmlEngine jako "lk".
 * Format URL obrazu: image://lk/<klucz>/<frameId>
 */
class GlobalVideoProvider : public QQuickImageProvider {
public:
    GlobalVideoProvider();
    void updateFrame(const QString &key, QImage image);
    void removeFrame(const QString &key);
    QImage requestImage(const QString &id, QSize *size,
                        const QSize &requestedSize) override;

private:
    QMutex _mutex;
    QHash<QString, QImage> _frames;
};

/**
 * Reprezentuje jeden strumień wideo (lokalny lub zdalny).
 * Eksponowany do QML; właściwość "source" zwraca aktualny URL obrazu.
 */
class VideoSurface : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString source READ source NOTIFY frameReady)

public:
    explicit VideoSurface(GlobalVideoProvider *provider, const QString &key,
                          QObject *parent = nullptr);

    QString source() const;

    // Wywoływane z wątku roboczego (strumień LiveKit)
    void onNewFrame(const livekit::VideoFrameEvent &event);

    // Wywoływane z wątku kamery (lokalny podgląd)
    void onLocalFrame(const livekit::VideoFrame &frame);

signals:
    void frameReady();

private:
    void processFrame(const livekit::VideoFrame &frame);

    GlobalVideoProvider *_provider; // nie jest właścicielem
    QString _key;
    int _frame_id = 0;
};
