#pragma once

#include <QObject>
#include <QTimer>
#include <QString>
#include <QVariant>

class MusicController : public QObject
{
    Q_OBJECT

    Q_PROPERTY(QString title READ title NOTIFY stateChanged)
    Q_PROPERTY(QString artist READ artist NOTIFY stateChanged)
    Q_PROPERTY(QString artUrl READ artUrl NOTIFY stateChanged)
    Q_PROPERTY(QString playbackStatus READ playbackStatus NOTIFY stateChanged)

    Q_PROPERTY(bool hasPlayer READ hasPlayer NOTIFY stateChanged)
    Q_PROPERTY(bool canGoNext READ canGoNext NOTIFY stateChanged)
    Q_PROPERTY(bool canGoPrevious READ canGoPrevious NOTIFY stateChanged)
    Q_PROPERTY(bool canSeek READ canSeek NOTIFY stateChanged)

    Q_PROPERTY(double position READ position NOTIFY stateChanged)
    Q_PROPERTY(double duration READ duration NOTIFY stateChanged)

public:
    explicit MusicController(QObject *parent = nullptr);

    QString title() const;
    QString artist() const;
    QString artUrl() const;
    QString playbackStatus() const;

    bool hasPlayer() const;
    bool canGoNext() const;
    bool canGoPrevious() const;
    bool canSeek() const;

    double position() const;
    double duration() const;

    Q_INVOKABLE void togglePlayback();
    Q_INVOKABLE void next();
    Q_INVOKABLE void previous();
    Q_INVOKABLE void seek(double seconds);

signals:
    void stateChanged();

private:
    void refresh();
    void detectPlayer();

    QVariant readProperty(const QString &propertyName) const;
    void callPlayerMethod(const QString &methodName);

    QString m_service;
    QString m_title;
    QString m_artist;
    QString m_artUrl;
    QString m_playbackStatus;
    QString m_trackId;

    bool m_hasPlayer = false;
    bool m_canGoNext = false;
    bool m_canGoPrevious = false;
    bool m_canSeek = false;

    double m_position = 0.0;
    double m_duration = 0.0;

    QTimer m_timer;
};