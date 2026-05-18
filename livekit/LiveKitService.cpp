#include "LiveKitService.h"
#include "AudioGenerator.h"
#include "VideoGenerator.h"

#include <QDebug>

LiveKitService::LiveKitService()
    : m_videoReceiver(new VideoFrameReceiver())
    , m_audioReceiver(new AudioFrameReceiver())
{}

LiveKitService::~LiveKitService() {
    shutdown();
}

bool LiveKitService::connect(const std::string &url, const std::string &token) {
    livekit::RoomOptions opts;
    opts.auto_subscribe = true;
    opts.dynacast = true;

    m_delegate = std::make_unique<LivekitRoomDelegate>();
    m_delegate->videoReceiver = m_videoReceiver;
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

    // Video track
    auto videoSource = std::make_shared<livekit::VideoSource>(1280, 720);
    auto videoTrack =
        livekit::LocalVideoTrack::createLocalVideoTrack("video", videoSource);

    livekit::TrackPublishOptions videoOpts;
    videoOpts.source = livekit::TrackSource::SOURCE_CAMERA;

    try {
        m_room.localParticipant()->publishTrack(videoTrack, videoOpts);
        qDebug() << "Published video track";
    } catch (const std::exception &e) {
        qWarning() << "Failed to publish video:" << e.what();
        return false;
    }

    m_running = true;
    m_audioThread = std::thread(generateAudioThread, audioSource, std::ref(m_running));
    m_videoThread = std::thread(generateVideoThread, videoSource, std::ref(m_running));

    return true;
}

void LiveKitService::shutdown() {
    if (!m_running.exchange(false))
        return;

    if (m_audioThread.joinable())
        m_audioThread.join();
    if (m_videoThread.joinable())
        m_videoThread.join();

    livekit::shutdown();
}
