#pragma once

#include <QObject>
#include <QString>

class ShortcutModel;

class ShortcutStorage : public QObject
{
    Q_OBJECT

public:
    explicit ShortcutStorage(
        ShortcutModel *model,
        QObject *parent = nullptr);

    bool load();
    bool save();

    QString filePath() const;

private:
    QString storageDirectory() const;

    ShortcutModel *m_model = nullptr;
    QString m_filePath;
    bool m_loading = false;
};