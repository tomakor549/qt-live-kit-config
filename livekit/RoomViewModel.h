#pragma once

#include "LiveKitService.h"
#include "MediaReceivers.h"
#include "VideoSurface.h"

#include <QAudioSink>
#include <QIODevice>
#include <QList>
#include <QMap>
#include <QObject>

/**
 * ViewModel eksponowany do QML.
 * Zarządza połączeniem LiveKit, lokalną powierzchnią wideo
 * oraz dynamiczną listą zdalnych uczestników.
 */
class RoomViewModel : public QObject {
    Q_OBJECT
    Q_PROPERTY(QObject* localSurface READ localSurface CONSTANT)
    Q_PROPERTY(QList<QObject*> remoteSurfaces READ remoteSurfaces NOTIFY remoteSurfacesChanged)

public:
    explicit RoomViewModel(GlobalVideoProvider *provider, QObject *parent = nullptr);
    ~RoomViewModel() override;

    void connectToRoom(const QString &url, const QString &token);
    void shutdown();

    QObject* localSurface() const { return _local_surface; }
    QList<QObject*> remoteSurfaces() const { return _remote_surfaces; }

signals:
    void remoteSurfacesChanged();

private:
    void onVideoSubscribed(const QString &identity, const QString &sid,
                           VideoFrameReceiver *receiver);
    void onAudioSubscribed(const QString &identity, const QString &sid,
                           AudioFrameReceiver *receiver);
    void onVideoUnsubscribed(const QString &sid);
    void onAudioUnsubscribed(const QString &sid);

    GlobalVideoProvider *_provider;  // nie jest właścicielem; engine jest właścicielem
    LiveKitService       _service;

    VideoSurface *_local_surface = nullptr;

    QMap<QString, VideoSurface*>       _video_surfaces;
    QMap<QString, VideoFrameReceiver*> _video_receivers;  // ViewModel jest właścicielem
    QMap<QString, AudioFrameReceiver*> _audio_receivers;  // ViewModel jest właścicielem
    QMap<QString, QAudioSink*>         _audio_sinks;

    QList<QObject*> _remote_surfaces;
};
