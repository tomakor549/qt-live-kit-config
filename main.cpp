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
        "eyJleHAiOjE3NzkxODc0MzIsImlkZW50aXR5IjoidXNlcjEiLCJpc3MiOiJBUElqZnd1"
        "WkVxamdDcWYiLCJuYW1lIjoidXNlcjEiLCJuYmYiOjE3NzkxMDEwMzIsInN1YiI6InVz"
        "ZXIxIiwidmlkZW8iOnsicm9vbSI6Im1vamEtcG9rb2oiLCJyb29tSm9pbiI6dHJ1ZX19"
        ".UN8cTSdGnHBEga4gcto15hdCD7p7Lur28YkcbKMvymI";

    // Image provider rejestrujemy przed utworzeniem engine
    auto *provider = new VideoFrameProvider();  // silnik przejmuje własność
    auto *videoSurface = new VideoSurface(provider, &app);

    LiveKitService service;

    // Podłączamy odbiór ramek PRZED połączeniem, żeby nie stracić pierwszych klatek
    QObject::connect(service.videoReceiver(), &VideoFrameReceiver::newVideoFrame,
                     videoSurface, &VideoSurface::onNewFrame, Qt::DirectConnection);

    service.connect(url, token);

    QObject::connect(&app, &QGuiApplication::aboutToQuit, [&service]() {
        service.shutdown();
    });

    QQmlApplicationEngine engine;
    engine.addImageProvider(QStringLiteral("livekit"), provider);
    engine.rootContext()->setContextProperty(QStringLiteral("videoSurface"), videoSurface);

    QObject::connect(
        &engine, &QQmlApplicationEngine::objectCreationFailed, &app,
        []() { QCoreApplication::exit(-1); }, Qt::QueuedConnection);

    engine.loadFromModule("Livekit", "Main");
    return QCoreApplication::exec();
}
