#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <livekit/livekit.h>   // ← dodaj

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    // LiveKit init
    livekit::initialize(livekit::LogLevel::Info, livekit::LogSink::kConsole);

    auto room = std::make_unique<livekit::Room>();
    livekit::RoomOptions opts;
    opts.auto_subscribe = true;

    std::string url = "ws://localhost:7880";
    std::string token = "eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9.eyJleHAiOjE3NzczMTY5NTIsImlkZW50aXR5IjoidGVzdHVzZXIiLCJpc3MiOiJkZXZrZXkiLCJuYW1lIjoidGVzdHVzZXIiLCJuYmYiOjE3NzczMTMzNTIsInN1YiI6InRlc3R1c2VyIiwidmlkZW8iOnsicm9vbSI6InRlc3QiLCJyb29tSm9pbiI6dHJ1ZX19.b7QXaCmnzU_wxQo44R17TxT7jIcV_ncOOWon14GqEEU"; //"<wygeneruj_token>";

    if (!room->Connect(url, token, opts)) {
        qCritical() << "Failed to connect to LiveKit";
    } else {
        qDebug() << "Connected to room!";
    }

    QQmlApplicationEngine engine;
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreationFailed,
                     &app, []() { QCoreApplication::exit(-1); }, Qt::QueuedConnection);

    engine.loadFromModule("Livekit", "Main");
    return QCoreApplication::exec();
}