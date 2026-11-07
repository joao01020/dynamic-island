#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QCoreApplication>
#include <QDebug>
#include <QWindow>
#include <QQuickWindow>
#include <QMargins>
#include <QRegion>
#include <QRect>
#include <QtMath>

#ifdef HAS_LAYERSHELLQT
#include <LayerShellQt/Shell>
#include <LayerShellQt/Window>
#endif

#include "integrations/music/MusicController.h"
#include "integrations/shortcuts/ShortcutModel.h"
#include "integrations/shortcuts/ShortcutManager.h"
#include "integrations/shortcuts/ShortcutStorage.h"

#ifdef HAS_LAYERSHELLQT

class LayerShellController : public QObject
{
    Q_OBJECT

public:
    explicit LayerShellController(QObject *parent = nullptr)
        : QObject(parent)
    {
    }

    void setWindow(QQuickWindow *quickWindow)
    {
        m_quickWindow = quickWindow;
    }

    Q_INVOKABLE void updateInputRegion(
        qreal islandX,
        qreal islandY,
        qreal islandWidth,
        qreal islandHeight,
        qreal popupX,
        qreal popupY,
        qreal popupWidth,
        qreal popupHeight,
        bool popupVisible)
    {
        if (!m_quickWindow)
            return;

        QRegion inputRegion;

        const int islandLeft = qFloor(islandX) - 2;
        const int islandTop = qFloor(islandY) - 2;
        const int islandRight = qCeil(islandX + islandWidth) + 2;
        const int islandBottom = qCeil(islandY + islandHeight) + 2;

        inputRegion += QRect(
            islandLeft,
            islandTop,
            islandRight - islandLeft,
            islandBottom - islandTop);

        if (popupVisible && popupWidth > 0 && popupHeight > 0)
        {
            const int popupLeft = qFloor(popupX) - 2;
            const int popupTop = qFloor(popupY) - 2;
            const int popupRight = qCeil(popupX + popupWidth) + 2;
            const int popupBottom = qCeil(popupY + popupHeight) + 2;

            inputRegion += QRect(
                popupLeft,
                popupTop,
                popupRight - popupLeft,
                popupBottom - popupTop);
        }

        m_quickWindow->setMask(inputRegion);
    }

private:
    QQuickWindow *m_quickWindow = nullptr;
};

#endif

int main(int argc, char *argv[])
{
#ifdef HAS_LAYERSHELLQT
    LayerShellQt::Shell::useLayerShell();
#endif

    QGuiApplication app(argc, argv);

    QCoreApplication::setApplicationName("DynamicIsland");
    QCoreApplication::setApplicationVersion("0.1.0");
    QCoreApplication::setOrganizationName("DynamicIsland");

    MusicController musicController;

    ShortcutModel shortcutModel;
    ShortcutStorage shortcutStorage(&shortcutModel);
    ShortcutManager shortcutManager(&shortcutModel);

#ifdef HAS_LAYERSHELLQT
    LayerShellController layerShellController;
#endif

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

#ifdef HAS_LAYERSHELLQT
    context->setContextProperty(
        "layerShellController",
        &layerShellController);
#endif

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

    quickWindow->setVisible(false);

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
    anchors.setFlag(LayerShellQt::Window::AnchorBottom);
    anchors.setFlag(LayerShellQt::Window::AnchorLeft);
    anchors.setFlag(LayerShellQt::Window::AnchorRight);

    layerWindow->setAnchors(anchors);
    layerWindow->setExclusiveZone(0);

    layerWindow->setKeyboardInteractivity(
        LayerShellQt::Window::KeyboardInteractivityOnDemand);

    layerWindow->setScope("dynamic-island");
    layerWindow->setMargins(QMargins(0, 0, 0, 0));

    layerShellController.setWindow(quickWindow);

    quickWindow->setVisible(true);

    qInfo() << "LayerShell configured successfully.";

#else

    qWarning()
        << "LayerShellQt is unavailable. "
        << "Starting with a regular window.";

    rootWindow->setVisible(true);

#endif

    qInfo() << "Dynamic Island started.";

    return app.exec();
}

#ifdef HAS_LAYERSHELLQT
#include "main.moc"
#endif