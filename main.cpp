#include "livekit/LiveKitService.h"
#include "livekit/VideoSurface.h"

#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <livekit/livekit.h>

int main(int argc, char *argv[]) {
  QGuiApplication app(argc, argv);

  livekit::initialize(livekit::LogLevel::Info, livekit::LogSink::kConsole);

  const std::string url = "wss://test-rtduq0pl.livekit.cloud";
  const std::string token =
      "eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9."
      "eyJleHAiOjE3NzkzNTI5OTEsImlkZW50aXR5IjoiVG9tZWsgS29ybiB0ZXN0IiwiaXNzIjoi"
      "QVBJamZ3dVpFcWpnQ3FmIiwibmFtZSI6IlRvbWVrIEtvcm4gdGVzdCIsIm5iZiI6MTc3OTI2"
      "NjU5MSwic3ViIjoiVG9tZWsgS29ybiB0ZXN0IiwidmlkZW8iOnsicm9vbSI6Im1vamEtcG9r"
      "b2oiLCJyb29tSm9pbiI6dHJ1ZX19.GTYwLHkudTe8E1yoQIHj_3eLHv-"
      "AktqnxMnEQKhRvwU";

  // Image provider rejestrujemy przed utworzeniem engine
  auto *provider = new VideoFrameProvider();
  auto *provider2 = new VideoFrameProvider();
  auto *localProvider = new VideoFrameProvider();
  auto *videoSurface = new VideoSurface(provider, &app);
  auto *videoSurface2 = new VideoSurface(provider2, &app);
  auto *localSurface = new VideoSurface(localProvider, &app);

  LiveKitService service;

  // Podłączamy odbiór ramek PRZED połączeniem, żeby nie stracić pierwszych
  // klatek
  QObject::connect(service.videoReceiver(), &VideoFrameReceiver::newVideoFrame,
                   videoSurface, &VideoSurface::onNewFrame,
                   Qt::DirectConnection);
  QObject::connect(service.videoReceiver2(), &VideoFrameReceiver::newVideoFrame,
                   videoSurface2, &VideoSurface::onNewFrame,
                   Qt::DirectConnection);

  service.connect(url, token, [localSurface](const livekit::VideoFrame &frame) {
    localSurface->onLocalFrame(frame);
  });

  QObject::connect(&app, &QGuiApplication::aboutToQuit,
                   [&service]() { service.shutdown(); });

  QQmlApplicationEngine engine;
  engine.addImageProvider(QStringLiteral("livekit"), provider);
  engine.addImageProvider(QStringLiteral("livekit2"), provider2);
  engine.addImageProvider(QStringLiteral("livekit-local"), localProvider);
  engine.rootContext()->setContextProperty(QStringLiteral("videoSurface"),
                                           videoSurface);
  engine.rootContext()->setContextProperty(QStringLiteral("videoSurface2"),
                                           videoSurface2);
  engine.rootContext()->setContextProperty(QStringLiteral("localSurface"),
                                           localSurface);

  QObject::connect(
      &engine, &QQmlApplicationEngine::objectCreationFailed, &app,
      []() { QCoreApplication::exit(-1); }, Qt::QueuedConnection);

  engine.loadFromModule("Livekit", "Main");
  return QCoreApplication::exec();
}
