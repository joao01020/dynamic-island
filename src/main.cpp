
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QCoreApplication>
#include <QDebug>
#include <QWindow>

#ifdef HAS_LAYERSHELLQT
#include <LayerShellQt/Shell>
#include <LayerShellQt/Window>
#include <QQuickWindow>
#include <QScreen>
#include <QMargins>
#endif

#include "integrations/music/MusicController.h"
#include "integrations/shortcuts/ShortcutModel.h"
#include "integrations/shortcuts/ShortcutManager.h"

int main(int argc, char *argv[])
{
#ifdef HAS_LAYERSHELLQT
    LayerShellQt::Shell::useLayerShell();
#endif

    QGuiApplication app(argc, argv);

    QCoreApplication::setApplicationName("DynamicIsland");
    QCoreApplication::setApplicationVersion("0.1.0");

    MusicController musicController;

    ShortcutModel shortcutModel;
    ShortcutManager shortcutManager(&shortcutModel);

    QQmlApplicationEngine engine;

    QQmlContext *context = engine.rootContext();

    context->setContextProperty("musicController", &musicController);
    context->setContextProperty("shortcutModel", &shortcutModel);
    context->setContextProperty("shortcutManager", &shortcutManager);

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

    if (engine.rootObjects().isEmpty())
    {
        qCritical() << "Failed to load Dynamic Island QML.";
        return -1;
    }

    auto *rootWindow = qobject_cast<QWindow *>(
        engine.rootObjects().constFirst());

    if (!rootWindow)
    {
        qCritical() << "Could not obtain the main window.";
        return -1;
    }

#ifdef HAS_LAYERSHELLQT

    auto *quickWindow = qobject_cast<QQuickWindow *>(rootWindow);

    if (!quickWindow)
    {
        qCritical() << "The main window is not a QQuickWindow.";
        return -1;
    }

    LayerShellQt::Window *layerWindow =
        LayerShellQt::Window::get(quickWindow);

    if (!layerWindow)
    {
        qCritical() << "Could not initialize LayerShellQt.";
        return -1;
    }

    layerWindow->setLayer(
        LayerShellQt::Window::LayerTop);

    LayerShellQt::Window::Anchors anchors;

    anchors.setFlag(LayerShellQt::Window::AnchorTop);
    anchors.setFlag(LayerShellQt::Window::AnchorLeft);

    layerWindow->setAnchors(anchors);

    layerWindow->setKeyboardInteractivity(
        LayerShellQt::Window::KeyboardInteractivityOnDemand);

    layerWindow->setScope("dynamic-island");

    const auto updateMargins = [quickWindow, layerWindow]()
    {
        QScreen *screen = quickWindow->screen();

        if (!screen)
        {
            return;
        }

        const int screenWidth = screen->geometry().width();

        const int leftMargin = qMax(
            0,
            (screenWidth - quickWindow->width()) / 2);

        layerWindow->setMargins(
            QMargins(leftMargin, 8, 0, 0));
    };

    QObject::connect(
        quickWindow,
        &QWindow::widthChanged,
        &app,
        [updateMargins](int)
        {
            updateMargins();
        });

    QObject::connect(
        quickWindow,
        &QWindow::screenChanged,
        &app,
        [updateMargins](QScreen *)
        {
            updateMargins();
        });

    updateMargins();

#endif

    rootWindow->setVisible(true);

    return app.exec();
}
