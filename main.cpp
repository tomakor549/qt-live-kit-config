#include "livekitroomdelegate.h"
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <livekit/livekit.h> // ← dodaj

std::atomic<bool> g_running{true};

void livekitTest();
void generateAudioThread(std::shared_ptr<livekit::AudioSource> audioSource);
void generateVideoThread(std::shared_ptr<livekit::VideoSource> videoSource);

auto videoReceiver = new VideoFrameReceiver();
auto audioReceiver = new AudioFrameReceiver();

int main(int argc, char *argv[]) {
  QGuiApplication app(argc, argv);

  livekitTest();

  QQmlApplicationEngine engine;
  QObject::connect(
      &engine, &QQmlApplicationEngine::objectCreationFailed, &app,
      []() { QCoreApplication::exit(-1); }, Qt::QueuedConnection);

  QObject::connect(&app, &QGuiApplication::aboutToQuit, []() {
    g_running = false;
    livekit::shutdown();
  });

  engine.loadFromModule("Livekit", "Main");
  return QCoreApplication::exec();
}

void livekitTest() {
  std::string url =
      "wss://test-rtduq0pl.livekit.cloud"; //"ws://localhost:7880";
  std::string token =
      "eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9."
      "eyJleHAiOjE3NzkxODc0MzIsImlkZW50aXR5IjoidXNlcjEiLCJpc3MiOiJBUElqZnd1"
      "WkVxamdDcWYiLCJuYW1lIjoidXNlcjEiLCJuYmYiOjE3NzkxMDEwMzIsInN1YiI6InVz"
      "ZXIxIiwidmlkZW8iOnsicm9vbSI6Im1vamEtcG9rb2oiLCJyb29tSm9pbiI6dHJ1ZX19"
      ".UN8cTSdGnHBEga4gcto15hdCD7p7Lur28YkcbKMvymI";
  // "eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9."
  // "eyJleHAiOjE3NzkxODE5OTMsImlkZW50aXR5IjoidGVzdHVzZXIiLCJpc3MiOiJkZXZr"
  // "ZXki"
  // "LCJuYW1lIjoidGVzdHVzZXIiLCJuYmYiOjE3NzkwOTU1OTMsInN1YiI6InRlc3R1c2Vy"
  // "Iiwi"
  // "dmlkZW8iOnsicm9vbSI6InRlc3QiLCJyb29tSm9pbiI6dHJ1ZX19.D3Rlabpn_v_"
  // "BDeH5SBjvjPy_15N8UjMD63uKYl5Zluk"; //"<wygeneruj_token>";

  // LiveKit init
  livekit::initialize(livekit::LogLevel::Info, livekit::LogSink::kConsole);

  livekit::Room room;
  livekit::RoomOptions opts;
  opts.auto_subscribe = true;
  opts.dynacast = true;

  // === Delegate + Receivers ===
  auto delegate = std::make_unique<LivekitRoomDelegate>();

  delegate->videoReceiver = videoReceiver;
  delegate->audioReceiver = audioReceiver;

  room.setDelegate(delegate.get());

  // Łączenie z pokojem
  if (!room.Connect(url, token, opts)) {
    livekit::shutdown();
    qCritical() << "Failed to connect to LiveKit";
    return;
  }

  qDebug() << "Connected to room!";

  // Podłącz sygnały (tutaj lub w QML)
  QObject::connect(videoReceiver, &VideoFrameReceiver::newVideoFrame,
                   [](const livekit::VideoFrameEvent &frame) {
                     qDebug() << "New video frame received";
                   });

  QObject::connect(audioReceiver, &AudioFrameReceiver::newAudioFrame,
                   [](const livekit::AudioFrameEvent &frame) {
                     qDebug() << "New audio frame received";
                   });

  ////===============================================================AUDIO============================================================
  // Create and publish audio track
  auto audioSource = std::make_shared<livekit::AudioSource>(48000, 1, 10);
  auto audioTrack =
      livekit::LocalAudioTrack::createLocalAudioTrack("audio", audioSource);

  livekit::TrackPublishOptions audioOpts;
  audioOpts.source = livekit::TrackSource::SOURCE_MICROPHONE;

  try {
    room.localParticipant()->publishTrack(audioTrack, audioOpts);
    qDebug() << "Published audio track";
  } catch (const std::exception &e) {
    qWarning() << "Failed to publish audio: " << e.what() << "\n";
    return;
  }

  ////===============================================================VIDEO============================================================
  // Create and publish video track
  auto videoSource = std::make_shared<livekit::VideoSource>(1280, 720);
  auto videoTrack =
      livekit::LocalVideoTrack::createLocalVideoTrack("video", videoSource);

  livekit::TrackPublishOptions videoOpts;
  videoOpts.source = livekit::TrackSource::SOURCE_CAMERA;

  try {
    room.localParticipant()->publishTrack(videoTrack, videoOpts);
    qDebug() << "Published video track";
  } catch (const std::exception &e) {
    qWarning() << "Failed to publish video: " << e.what() << "\n";
    return;
  }

  // Start audio and video generation threads
  std::thread audioThread(generateAudioThread, audioSource);
  std::thread videoThread(generateVideoThread, videoSource);

  audioThread.detach();
  videoThread.detach();
}

// Generate a simple sine wave audio tone (440 Hz)
void generateAudioThread(std::shared_ptr<livekit::AudioSource> audioSource) {
  const int sample_rate = 48000;
  const int channels = 1;
  const int samples_per_10ms = sample_rate / 100; // 10ms chunks
  const double frequency = 440.0;                 // A4 note

  std::vector<int16_t> buffer(samples_per_10ms * channels);
  size_t sample_index = 0;

  while (g_running) {
    // Generate sine wave samples
    for (int i = 0; i < samples_per_10ms; ++i) {
      double t = static_cast<double>(sample_index++) / sample_rate;
      double sample = std::sin(2.0 * M_PI * frequency * t);
      buffer[i] = static_cast<int16_t>(sample * 16000.0);
    }

    // Create AudioFrame and push it
    livekit::AudioFrame frame(buffer, sample_rate, channels, samples_per_10ms);
    audioSource->captureFrame(frame);

    std::this_thread::sleep_for(std::chrono::milliseconds(10));
  }
}

// Generate animated color gradient video
void generateVideoThread(std::shared_ptr<livekit::VideoSource> videoSource) {
  const int width = 1280;
  const int height = 720;
  const int fps = 30;
  int frame_count = 0;

  while (g_running) {
    // Create a VideoFrame with RGBA format
    auto frame = livekit::VideoFrame::create(width, height,
                                             livekit::VideoBufferType::RGBA);

    // Generate a moving color gradient
    uint8_t hue = (frame_count * 2) % 256;
    uint8_t *buffer = frame.data();

    for (int y = 0; y < height; ++y) {
      for (int x = 0; x < width; ++x) {
        int idx = (y * width + x) * 4;
        buffer[idx + 0] = static_cast<uint8_t>((x * 255) / width);  // R
        buffer[idx + 1] = static_cast<uint8_t>((y * 255) / height); // G
        buffer[idx + 2] = hue;                                      // B
        buffer[idx + 3] = 255;                                      // A
      }
    }

    // Push video frame
    videoSource->captureFrame(frame);
    frame_count++;

    std::this_thread::sleep_for(std::chrono::milliseconds(1000 / fps));
  }
}
