
#include "MusicController.h"

#include <QDBusConnection>
#include <QDBusConnectionInterface>
#include <QDBusInterface>
#include <QDBusReply>
#include <QDBusVariant>
#include <QDBusObjectPath>
#include <QVariantMap>
#include <QVariantList>
#include <QStringList>
#include <QMetaType>
#include <QDebug>
#include <QtGlobal>

namespace
{
    QVariant unwrapVariant(QVariant value)
    {
        while (value.metaType().id() == QMetaType::fromType<QDBusVariant>().id())
        {
            value = value.value<QDBusVariant>().variant();
        }

        return value;
    }

    QString readArtist(const QVariant &value)
    {
        const QVariant artist = unwrapVariant(value);

        if (artist.metaType().id() == QMetaType::fromType<QString>().id())
        {
            return artist.toString().trimmed();
        }

        if (artist.metaType().id() == QMetaType::fromType<QStringList>().id())
        {
            return artist.toStringList().join(", ").trimmed();
        }

        if (artist.metaType().id() == QMetaType::fromType<QVariantList>().id())
        {
            QStringList artists;

            for (const QVariant &item : artist.toList())
            {
                const QString name =
                    unwrapVariant(item).toString().trimmed();

                if (!name.isEmpty())
                {
                    artists.append(name);
                }
            }

            return artists.join(", ");
        }

        return artist.toString().trimmed();
    }

    QVariantMap readMetadataMap(const QVariant &value)
    {
        const QVariant metadata = unwrapVariant(value);

        if (metadata.metaType().id() == QMetaType::fromType<QVariantMap>().id())
        {
            return metadata.toMap();
        }

        return {};
    }
}

MusicController::MusicController(QObject *parent)
    : QObject(parent)
{
    connect(
        &m_timer,
        &QTimer::timeout,
        this,
        &MusicController::refresh);

    m_timer.start(500);

    refresh();
}

QString MusicController::title() const
{
    return m_title;
}

QString MusicController::artist() const
{
    return m_artist;
}

QString MusicController::artUrl() const
{
    return m_artUrl;
}

QString MusicController::playbackStatus() const
{
    return m_playbackStatus;
}

bool MusicController::hasPlayer() const
{
    return m_hasPlayer;
}

bool MusicController::canGoNext() const
{
    return m_canGoNext;
}

bool MusicController::canGoPrevious() const
{
    return m_canGoPrevious;
}

bool MusicController::canSeek() const
{
    return m_canSeek;
}

double MusicController::position() const
{
    return m_position;
}

double MusicController::duration() const
{
    return m_duration;
}

void MusicController::detectPlayer()
{
    const auto bus = QDBusConnection::sessionBus();
    auto *interface = bus.interface();

    if (!interface)
    {
        return;
    }

    QDBusReply<QStringList> reply =
        interface->registeredServiceNames();

    if (!reply.isValid())
    {
        qWarning() << "Could not list D-Bus services:"
                   << reply.error().message();
        return;
    }

    QStringList players;

    for (const QString &service : reply.value())
    {
        if (service.startsWith(
                QStringLiteral("org.mpris.MediaPlayer2.")))
        {
            players.append(service);
        }
    }

    if (players.isEmpty())
    {
        m_service.clear();
        return;
    }

    // Preserve the current player while it remains registered.
    if (!m_service.isEmpty() && players.contains(m_service))
    {
        return;
    }

    // Prefer a player that is currently playing.
    for (const QString &service : players)
    {
        QDBusInterface properties(
            service,
            "/org/mpris/MediaPlayer2",
            "org.freedesktop.DBus.Properties",
            bus);

        QDBusReply<QDBusVariant> statusReply =
            properties.call(
                "Get",
                QStringLiteral("org.mpris.MediaPlayer2.Player"),
                QStringLiteral("PlaybackStatus"));

        if (statusReply.isValid() &&
            unwrapVariant(statusReply.value().variant()).toString() == QStringLiteral("Playing"))
        {
            m_service = service;
            return;
        }
    }

    m_service = players.first();
}

QVariant MusicController::readProperty(
    const QString &propertyName) const
{
    if (m_service.isEmpty())
    {
        return {};
    }

    QDBusInterface properties(
        m_service,
        "/org/mpris/MediaPlayer2",
        "org.freedesktop.DBus.Properties",
        QDBusConnection::sessionBus());

    QDBusReply<QDBusVariant> reply =
        properties.call(
            "Get",
            QStringLiteral("org.mpris.MediaPlayer2.Player"),
            propertyName);

    if (!reply.isValid())
    {
        return {};
    }

    return unwrapVariant(reply.value().variant());
}

void MusicController::callPlayerMethod(
    const QString &methodName)
{
    if (m_service.isEmpty())
    {
        return;
    }

    QDBusInterface player(
        m_service,
        "/org/mpris/MediaPlayer2",
        "org.mpris.MediaPlayer2.Player",
        QDBusConnection::sessionBus());

    const QDBusMessage reply = player.call(methodName);

    if (reply.type() == QDBusMessage::ErrorMessage)
    {
        qWarning() << "MPRIS command failed:"
                   << methodName
                   << reply.errorMessage();
    }
}

void MusicController::refresh()
{
    detectPlayer();

    if (m_service.isEmpty())
    {
        m_hasPlayer = false;
        m_title.clear();
        m_artist.clear();
        m_artUrl.clear();
        m_playbackStatus.clear();
        m_trackId.clear();

        m_position = 0.0;
        m_duration = 0.0;

        m_canGoNext = false;
        m_canGoPrevious = false;
        m_canSeek = false;

        emit stateChanged();
        return;
    }

    m_hasPlayer = true;

    m_playbackStatus =
        readProperty("PlaybackStatus").toString();

    // Read complete MPRIS metadata.
    const QVariant metadataValue =
        readProperty("Metadata");

    const QVariantMap metadata =
        readMetadataMap(metadataValue);

    // Track title.
    m_title = unwrapVariant(
                  metadata.value("xesam:title"))
                  .toString()
                  .trimmed();

    // Artist can be a string or a list.
    m_artist = readArtist(
        metadata.value("xesam:artist"));

    // Album artwork.
    m_artUrl = unwrapVariant(
                   metadata.value("mpris:artUrl"))
                   .toString()
                   .trimmed();

    // Track identifier.
    m_trackId = unwrapVariant(
                    metadata.value("mpris:trackid"))
                    .toString();

    // Track duration in microseconds.
    const qlonglong durationMicroseconds =
        unwrapVariant(
            metadata.value("mpris:length"))
            .toLongLong();

    m_duration =
        static_cast<double>(durationMicroseconds) / 1000000.0;

    // Current position in microseconds.
    const qlonglong positionMicroseconds =
        readProperty("Position").toLongLong();

    m_position =
        static_cast<double>(positionMicroseconds) / 1000000.0;

    // Supported playback capabilities.
    m_canGoNext =
        readProperty("CanGoNext").toBool();

    m_canGoPrevious =
        readProperty("CanGoPrevious").toBool();

    m_canSeek =
        readProperty("CanSeek").toBool();

    emit stateChanged();
}

void MusicController::togglePlayback()
{
    callPlayerMethod("PlayPause");
    refresh();
}

void MusicController::next()
{
    if (m_canGoNext)
    {
        callPlayerMethod("Next");
        refresh();
    }
}

void MusicController::previous()
{
    if (m_canGoPrevious)
    {
        callPlayerMethod("Previous");
        refresh();
    }
}

void MusicController::seek(double seconds)
{
    if (!m_canSeek || m_trackId.isEmpty())
    {
        return;
    }

    seconds = qBound(0.0, seconds, m_duration);

    QDBusInterface player(
        m_service,
        "/org/mpris/MediaPlayer2",
        "org.mpris.MediaPlayer2.Player",
        QDBusConnection::sessionBus());

    const QDBusMessage reply = player.call(
        "SetPosition",
        QVariant::fromValue(QDBusObjectPath(m_trackId)),
        static_cast<qlonglong>(seconds * 1000000.0));

    if (reply.type() == QDBusMessage::ErrorMessage)
    {
        qWarning() << "Could not seek:"
                   << reply.errorMessage();
    }

    refresh();
}
