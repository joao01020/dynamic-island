#pragma once

#include <QAbstractListModel>
#include <QByteArray>
#include <QHash>
#include <QList>
#include <QString>
#include <QVariant>
#include <QVariantMap>

struct Shortcut
{
    QString name;
    QString type;
    QString target;
    QString icon;
};

class ShortcutModel : public QAbstractListModel
{
    Q_OBJECT

    Q_PROPERTY(int count READ count NOTIFY countChanged)

public:
    enum ShortcutRoles
    {
        NameRole = Qt::UserRole + 1,
        TypeRole,
        TargetRole,
        IconRole
    };

    Q_ENUM(ShortcutRoles)

    explicit ShortcutModel(QObject *parent = nullptr);

    int rowCount(
        const QModelIndex &parent = QModelIndex()) const override;

    QVariant data(
        const QModelIndex &index,
        int role = Qt::DisplayRole) const override;

    QHash<int, QByteArray> roleNames() const override;

    int count() const;

    Q_INVOKABLE QVariantMap get(int index) const;

    Q_INVOKABLE bool addShortcut(
        const QString &name,
        const QString &type,
        const QString &target,
        const QString &icon);

    Q_INVOKABLE bool removeShortcut(int index);

    Q_INVOKABLE bool updateShortcut(
        int index,
        const QString &name,
        const QString &type,
        const QString &target,
        const QString &icon);

    Q_INVOKABLE void clear();

    const QList<Shortcut> &shortcuts() const;

    void setShortcuts(const QList<Shortcut> &shortcuts);

signals:
    void countChanged();
    void shortcutsChanged();

private:
    static bool isValidType(const QString &type);

    QList<Shortcut> m_shortcuts;
};