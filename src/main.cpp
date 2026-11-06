
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QCoreApplication>

#include "integrations/music/MusicController.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QCoreApplication::setApplicationName("DynamicIsland");
    QCoreApplication::setApplicationVersion("0.1.0");

    MusicController musicController;

    QQmlApplicationEngine engine;

    engine.rootContext()->setContextProperty(
        "musicController",
        &musicController);

    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []()
        {
            QCoreApplication::exit(-1);
        },
        Qt::QueuedConnection);

    engine.loadFromModule("DynamicIsland", "Main");

    return app.exec();
}
