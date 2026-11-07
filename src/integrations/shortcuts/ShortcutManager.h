
#pragma once

#include <QObject>
#include <QString>

class ShortcutModel;

class ShortcutManager : public QObject
{
    Q_OBJECT

public:
    explicit ShortcutManager(ShortcutModel *model, QObject *parent = nullptr);

    Q_INVOKABLE bool addShortcut(
        const QString &name,
        const QString &type,
        const QString &target,
        const QString &icon);

    Q_INVOKABLE bool openShortcut(int index);

private:
    ShortcutModel *m_model = nullptr;
};
