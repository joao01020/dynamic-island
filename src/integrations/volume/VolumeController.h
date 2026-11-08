#pragma once

#include <QObject>
#include <QString>
#include <QStringList>
#include <QTimer>

class VolumeController : public QObject
{
    Q_OBJECT

    Q_PROPERTY(int volume READ volume NOTIFY volumeChanged)
    Q_PROPERTY(bool muted READ muted NOTIFY mutedChanged)

public:
    explicit VolumeController(QObject *parent = nullptr);

    int volume() const;
    bool muted() const;

    Q_INVOKABLE void setVolume(int value);
    Q_INVOKABLE void setMuted(bool value);
    Q_INVOKABLE void toggleMute();
    Q_INVOKABLE void refresh();

signals:
    void volumeChanged();
    void mutedChanged();

private:
    bool executeWpctl(const QStringList &arguments, QString *output = nullptr);
    void updateState(int volume, bool muted);

    int m_volume = 0;
    bool m_muted = false;

    QTimer m_refreshTimer;
};
