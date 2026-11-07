
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QCoreApplication>
#include <QDebug>
#include <QWindow>
#include <QScreen>
#include <QMargins>

#ifdef HAS_LAYERSHELLQT
#include <LayerShellQt/Shell>
#include <LayerShellQt/Window>
#include <QQuickWindow>
#endif

#include "integrations/music/MusicController.h"
#include "integrations/shortcuts/ShortcutModel.h"
#include "integrations/shortcuts/ShortcutManager.h"

int main(int argc, char *argv[])
{
#ifdef HAS_LAYERSHELLQT
    // Enable LayerShellQt before creating the application.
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

    context->setContextProperty(
        "musicController",
        &musicController);

    context->setContextProperty(
        "shortcutModel",
        &shortcutModel);

    context->setContextProperty(
        "shortcutManager",
        &shortcutManager);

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

    // Keep the window hidden until LayerShellQt is configured.
    quickWindow->setVisible(false);

    LayerShellQt::Window *layerWindow =
        LayerShellQt::Window::get(quickWindow);

    if (!layerWindow)
    {
        qCritical() << "Could not initialize LayerShellQt.";
        return -1;
    }

    // Place the transparent surface above normal windows.
    layerWindow->setLayer(
        LayerShellQt::Window::LayerTop);

    // Anchor the surface to all four edges of the monitor.
    LayerShellQt::Window::Anchors anchors;

    anchors.setFlag(
        LayerShellQt::Window::AnchorTop);

    anchors.setFlag(
        LayerShellQt::Window::AnchorBottom);

    anchors.setFlag(
        LayerShellQt::Window::AnchorLeft);

    anchors.setFlag(
        LayerShellQt::Window::AnchorRight);

    layerWindow->setAnchors(anchors);

    // The surface must not reserve desktop space.
    layerWindow->setExclusiveZone(0);

    // Do not capture keyboard focus.
    layerWindow->setKeyboardInteractivity(
        LayerShellQt::Window::KeyboardInteractivityNone);

    // Identify the layer-shell surface.
    layerWindow->setScope("dynamic-island");

    // No margins: the surface occupies the complete output.
    layerWindow->setMargins(
        QMargins(0, 0, 0, 0));

    QScreen *screen = quickWindow->screen();

    if (!screen)
    {
        qCritical() << "Could not determine the target screen.";
        return -1;
    }

    qInfo() << "LayerShell configured:"
            << "screen =" << screen->geometry()
            << "anchors = top, bottom, left, right";

    // Show only after the layer-shell configuration is complete.
    quickWindow->setVisible(true);

#else

    qWarning()
        << "LayerShellQt is unavailable. "
        << "Starting with a regular window.";

    rootWindow->setVisible(true);

#endif

    qInfo() << "Dynamic Island started.";

    return app.exec();
}
