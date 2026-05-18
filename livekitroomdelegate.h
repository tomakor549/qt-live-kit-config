#include <QThread>
#include <livekit/livekit.h>
#include <livekit/remote_audio_track.h>
#include <livekit/remote_video_track.h>
#include <qdebug.h>
#include <qlogging.h>
#include <qobject.h>

class VideoFrameReceiver : public QObject {
  Q_OBJECT
public:
  explicit VideoFrameReceiver(QObject *parent = nullptr) : QObject(parent) {}

signals:
  void newVideoFrame(const livekit::VideoFrameEvent &frame);
};

class AudioFrameReceiver : public QObject {
  Q_OBJECT
public:
  explicit AudioFrameReceiver(QObject *parent = nullptr) : QObject(parent) {}

signals:
  void newAudioFrame(const livekit::AudioFrameEvent &frame);
};

class LivekitRoomDelegate : public livekit::RoomDelegate {
private:
  QMap<QString, std::shared_ptr<livekit::VideoStream>> _video_streams;
  QMap<QString, QThread *> _video_threads;

  QMap<QString, std::shared_ptr<livekit::AudioStream>> _audio_streams;
  QMap<QString, QThread *> _audio_threads;

public:
  VideoFrameReceiver *videoReceiver = nullptr;
  AudioFrameReceiver *audioReceiver = nullptr;

  void onTrackSubscribed(livekit::Room &room,
                         const livekit::TrackSubscribedEvent &event) override;

  void
  onTrackUnsubscribed(livekit::Room &room,
                      const livekit::TrackUnsubscribedEvent &event) override;
};