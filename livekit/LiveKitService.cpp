#include "LiveKitService.h"
#include "MediaGenerator.h"

#include <QDebug>

LiveKitService::LiveKitService()
    : m_videoReceiver(new VideoFrameReceiver()),
      m_videoReceiver2(new VideoFrameReceiver()),
      m_audioReceiver(new AudioFrameReceiver()) {}

LiveKitService::~LiveKitService() { shutdown(); }

bool LiveKitService::connect(const std::string &url, const std::string &token,
                             MediaGenerator::FrameCallback localPreviewCallback) {
  livekit::RoomOptions opts;
  opts.auto_subscribe = true;
  opts.dynacast = true;

  m_delegate = std::make_unique<LivekitRoomDelegate>();
  m_delegate->videoReceiver = m_videoReceiver;
  m_delegate->videoReceiver2 = m_videoReceiver2;
  m_delegate->audioReceiver = m_audioReceiver;

  m_room.setDelegate(m_delegate.get());

  if (!m_room.Connect(url, token, opts)) {
    qCritical() << "Failed to connect to LiveKit";
    return false;
  }

  qDebug() << "Connected to room!";

  QObject::connect(m_videoReceiver, &VideoFrameReceiver::newVideoFrame,
                   [](const livekit::VideoFrameEvent &) {
                     qDebug() << "New video frame received";
                   });

  QObject::connect(m_audioReceiver, &AudioFrameReceiver::newAudioFrame,
                   [](const livekit::AudioFrameEvent &) {
                     qDebug() << "New audio frame received";
                   });

  // Audio track
  auto audioSource = std::make_shared<livekit::AudioSource>(48000, 1, 10);
  auto audioTrack =
      livekit::LocalAudioTrack::createLocalAudioTrack("audio", audioSource);

  livekit::TrackPublishOptions audioOpts;
  audioOpts.source = livekit::TrackSource::SOURCE_MICROPHONE;

  try {
    m_room.localParticipant()->publishTrack(audioTrack, audioOpts);
    qDebug() << "Published audio track";
  } catch (const std::exception &e) {
    qWarning() << "Failed to publish audio:" << e.what();
    return false;
  }

  // Video track 1
  auto videoSource1 = std::make_shared<livekit::VideoSource>(1280, 720);
  auto videoTrack1 =
      livekit::LocalVideoTrack::createLocalVideoTrack("video1", videoSource1);

  livekit::TrackPublishOptions videoOpts;
  videoOpts.source = livekit::TrackSource::SOURCE_CAMERA;

  try {
    m_room.localParticipant()->publishTrack(videoTrack1, videoOpts);
    qDebug() << "Published video track 1";
  } catch (const std::exception &e) {
    qWarning() << "Failed to publish video 1:" << e.what();
    return false;
  }

  // Video track 2
  auto videoSource2 = std::make_shared<livekit::VideoSource>(1280, 720);
  auto videoTrack2 =
      livekit::LocalVideoTrack::createLocalVideoTrack("video2", videoSource2);

  livekit::TrackPublishOptions videoOpts2;
  videoOpts2.source = livekit::TrackSource::SOURCE_CAMERA;

  try {
    m_room.localParticipant()->publishTrack(videoTrack2, videoOpts2);
    qDebug() << "Published video track 2";
  } catch (const std::exception &e) {
    qWarning() << "Failed to publish video 2:" << e.what();
    return false;
  }

  m_mediaGenerator.start(audioSource, videoSource1, videoSource2, std::move(localPreviewCallback));

  return true;
}

void LiveKitService::shutdown() {
  m_mediaGenerator.stop();
  livekit::shutdown();
}
