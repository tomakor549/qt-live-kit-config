#include "RoomViewModel.h"

#include <QAudioFormat>
#include <QDebug>
#include <QMediaDevices>

RoomViewModel::RoomViewModel(GlobalVideoProvider *provider, QObject *parent)
    : QObject(parent), _provider(provider) {
  // Rejestracja callbacków przed wywołaniem connectToRoom()
  _service.setVideoSubscribedCallback(
      [this](const QString &identity, const QString &sid,
             VideoFrameReceiver *r) { onVideoSubscribed(identity, sid, r); });
  _service.setAudioSubscribedCallback(
      [this](const QString &identity, const QString &sid,
             AudioFrameReceiver *r) { onAudioSubscribed(identity, sid, r); });
  _service.setVideoUnsubscribedCallback(
      [this](const QString &sid) { onVideoUnsubscribed(sid); });
  _service.setAudioUnsubscribedCallback(
      [this](const QString &sid) { onAudioUnsubscribed(sid); });

  // Lokalna powierzchnia wideo (stały klucz "local")
  _local_surface = new VideoSurface(_provider, _local_surface_prefix, this);
}

RoomViewModel::~RoomViewModel() {
  // Receivers nie mają parenta Qt — usuwamy ręcznie
  for (auto *r : std::as_const(_video_receivers))
    delete r;
  for (auto *r : std::as_const(_audio_receivers))
    delete r;
}

void RoomViewModel::connectToRoom(const QString &url, const QString &token) {
  _service.connect(url.toStdString(), token.toStdString(),
                   [this](const livekit::VideoFrame &frame) {
                     _local_surface->onLocalFrame(frame);
                   });
}

void RoomViewModel::shutdown() { _service.shutdown(); }

void RoomViewModel::toggleAudio() {
  _audio_muted = !_audio_muted;
  _service.setAudioMuted(_audio_muted);
  emit audioMutedChanged();
}

void RoomViewModel::toggleVideo() {
  _video_muted = !_video_muted;
  _service.setVideoMuted(_video_muted);
  emit videoMutedChanged();
}

// ---------------------------------------------------------------------------

void RoomViewModel::onVideoSubscribed(const QString &identity,
                                      const QString &sid,
                                      VideoFrameReceiver *receiver) {
  qDebug() << "RoomViewModel: nowy strumień wideo od" << identity;

  const QString key = _remote_surface_prefix + sid;
  auto *surface = new VideoSurface(_provider, key, this);

  // Qt::DirectConnection — onNewFrame działa w wątku strumienia;
  // wewnętrznie używa invokeMethod do aktualizacji frameId na głównym wątku.
  QObject::connect(receiver, &VideoFrameReceiver::newVideoFrame, surface,
                   &VideoSurface::onNewFrame, Qt::DirectConnection);

  _video_receivers[sid] = receiver;
  _video_surfaces[sid] = surface;
  _remote_surfaces.append(surface);
  emit remoteSurfacesChanged();
}

void RoomViewModel::onAudioSubscribed(const QString &identity,
                                      const QString &sid,
                                      AudioFrameReceiver *receiver) {
  qDebug() << "RoomViewModel: nowy strumień audio od" << identity;

  QAudioFormat fmt;
  fmt.setSampleRate(48000);
  fmt.setChannelCount(1);
  fmt.setSampleFormat(QAudioFormat::Int16);

  auto *sink = new QAudioSink(QMediaDevices::defaultAudioOutput(), fmt, this);
  auto *device = sink->start(); // tryb push

  _audio_sinks[sid] = sink;
  _audio_receivers[sid] = receiver;

  // Zapis PCM odbywa się bezpośrednio w wątku strumienia
  // (Qt::DirectConnection). QAudioSink w trybie push używa wewnętrznego
  // ring-buffera, który jest bezpieczny do zapisu z innego wątku.
  QObject::connect(
      receiver, &AudioFrameReceiver::newAudioFrame, this,
      [device](const livekit::AudioFrameEvent &event) {
        const auto &pcm = event.frame.data();
        device->write(reinterpret_cast<const char *>(pcm.data()),
                      static_cast<qint64>(pcm.size()) * sizeof(int16_t));
      },
      Qt::DirectConnection);
}

void RoomViewModel::onVideoUnsubscribed(const QString &sid) {
  qDebug() << "RoomViewModel: strumień wideo odłączony, sid:" << sid;

  if (_video_surfaces.contains(sid)) {
    // Usuń klucz z providera przed usunięciem powierzchni
    _provider->removeFrame(_remote_surface_prefix + sid);
    auto *surface = _video_surfaces.take(sid);
    _remote_surfaces.removeOne(surface);
    delete surface;
    emit remoteSurfacesChanged();
  }
  if (_video_receivers.contains(sid)) {
    // Bezpieczne: wątek strumienia jest już zatrzymany przez delegata
    delete _video_receivers.take(sid);
  }
}

void RoomViewModel::onAudioUnsubscribed(const QString &sid) {
  qDebug() << "RoomViewModel: strumień audio odłączony, sid:" << sid;

  if (_audio_sinks.contains(sid)) {
    auto *sink = _audio_sinks.take(sid);
    sink->stop();
    delete sink;
  }
  if (_audio_receivers.contains(sid)) {
    delete _audio_receivers.take(sid);
  }
}
