#include "livekit/RoomViewModel.h"
#include "livekit/VideoSurface.h"

#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <livekit/livekit.h>

int main(int argc, char *argv[]) {
  QGuiApplication app(argc, argv);

  livekit::initialize(livekit::LogLevel::Info, livekit::LogSink::kConsole);

  const QString url = QStringLiteral("wss://test-rtduq0pl.livekit.cloud");
  const QString token = QStringLiteral(
      "eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9."
      "eyJleHAiOjE3NzkzNTI5MzIsImlkZW50aXR5IjoiTWljaGHFgiBSYWRlY2tpIiwiaXNzIjoi"
      "QVBJamZ3dVpFcWpnQ3FmIiwibmFtZSI6Ik1pY2hhxYIgUmFkZWNraSIsIm5iZiI6MTc3OTI2"
      "NjUzMiwic3ViIjoiTWljaGHFgiBSYWRlY2tpIiwidmlkZW8iOnsicm9vbSI6Im1vamEtcG9r"
      "b2oiLCJyb29tSm9pbiI6dHJ1ZX19.lztCvrMEmO8zrI1ckJx0-"
      "yN0sELxe96QTHgxtwIbzX0");

  // Jeden współdzielony provider obrazów dla wszystkich strumieni wideo.
  // engine.addImageProvider przejmuje własność obiektu.
  auto *global_provider = new GlobalVideoProvider();

  // ViewModel musi być zadeklarowany PRZED engine, żeby engine (i provider)
  // został zniszczony PIERWSZY (LIFO), co gwarantuje, że strumienie są
  // zatrzymane przed usunięciem providera.
  RoomViewModel view_model(global_provider);
  view_model.connectToRoom(url, token);

  QQmlApplicationEngine engine;
  engine.addImageProvider(QStringLiteral("lk"), global_provider);
  engine.rootContext()->setContextProperty(QStringLiteral("roomViewModel"),
                                           &view_model);

  // Zatrzymaj usługi przed wyjściem z pętli zdarzeń,
  // aby wątki strumieni nie piszały do providera po jego usunięciu.
  QObject::connect(&app, &QGuiApplication::aboutToQuit,
                   [&view_model]() { view_model.shutdown(); });

  QObject::connect(
      &engine, &QQmlApplicationEngine::objectCreationFailed, &app,
      []() { QCoreApplication::exit(-1); }, Qt::QueuedConnection);

  engine.loadFromModule("Livekit", "Main");
  return QCoreApplication::exec();
}
