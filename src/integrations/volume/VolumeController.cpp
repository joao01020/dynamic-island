#include "VolumeController.h"

#include <QProcess>
#include <QRegularExpression>
#include <QDebug>

#include <algorithm>

namespace
{
    const QString DEFAULT_AUDIO_SINK = "@DEFAULT_AUDIO_SINK@";
}

VolumeController::VolumeController(QObject *parent)
    : QObject(parent)
{
    connect(
        &m_refreshTimer,
        &QTimer::timeout,
        this,
        &VolumeController::refresh
    );

    refresh();

    // Detect external volume changes, including keyboard keys.
    m_refreshTimer.start(500);
}

int VolumeController::volume() const
{
    return m_volume;
}

bool VolumeController::muted() const
{
    return m_muted;
}

bool VolumeController::executeWpctl(
    const QStringList &arguments,
    QString *output
)
{
    QProcess process;

    process.start("wpctl", arguments);

    if (!process.waitForStarted(1000))
    {
        qWarning() << "Could not start wpctl.";
        return false;
    }

    if (!process.waitForFinished(1500))
    {
        process.kill();
        process.waitForFinished();

        qWarning() << "wpctl timed out.";
        return false;
    }

    if (process.exitStatus() != QProcess::NormalExit ||
        process.exitCode() != 0)
    {
        qWarning() << "wpctl failed:"
                   << process.readAllStandardError();

        return false;
    }

    if (output)
    {
        *output = QString::fromUtf8(
            process.readAllStandardOutput()
        ).trimmed();
    }

    return true;
}

void VolumeController::updateState(int volume, bool muted)
{
    volume = std::clamp(volume, 0, 100);

    if (m_volume != volume)
    {
        m_volume = volume;
        emit volumeChanged();
    }

    if (m_muted != muted)
    {
        m_muted = muted;
        emit mutedChanged();
    }
}

void VolumeController::refresh()
{
    QString output;

    if (!executeWpctl(
            {"get-volume", DEFAULT_AUDIO_SINK},
            &output))
    {
        return;
    }

    static const QRegularExpression expression(
        R"(Volume:\s*([\d.]+))"
    );

    const QRegularExpressionMatch match =
        expression.match(output);

    if (!match.hasMatch())
    {
        qWarning() << "Could not read system volume:" << output;
        return;
    }

    const double rawVolume = match.captured(1).toDouble();
    const int percentage = qRound(rawVolume * 100.0);
    const bool isMuted = output.contains("[MUTED]");

    updateState(percentage, isMuted);
}

void VolumeController::setVolume(int value)
{
    const int percentage = std::clamp(value, 0, 100);

    const QString normalizedVolume =
        QString::number(percentage / 100.0, 'f', 2);

    if (!executeWpctl({
            "set-volume",
            DEFAULT_AUDIO_SINK,
            normalizedVolume
        }))
    {
        return;
    }

    refresh();
}

void VolumeController::setMuted(bool value)
{
    if (!executeWpctl({
            "set-mute",
            DEFAULT_AUDIO_SINK,
            value ? "1" : "0"
        }))
    {
        return;
    }

    refresh();
}

void VolumeController::toggleMute()
{
    setMuted(!m_muted);
}
