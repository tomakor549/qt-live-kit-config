#include "livekit/LiveKitService.h"

#include <QGuiApplication>
#include <QQmlApplicationEngine>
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

    LiveKitService service;
    service.connect(url, token);

    QObject::connect(&app, &QGuiApplication::aboutToQuit, [&service]() {
        service.shutdown();
    });

    QQmlApplicationEngine engine;
    QObject::connect(
        &engine, &QQmlApplicationEngine::objectCreationFailed, &app,
        []() { QCoreApplication::exit(-1); }, Qt::QueuedConnection);

    engine.loadFromModule("Livekit", "Main");
    return QCoreApplication::exec();
}
