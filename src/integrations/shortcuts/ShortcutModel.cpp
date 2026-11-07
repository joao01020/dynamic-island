#include "ShortcutModel.h"

ShortcutModel::ShortcutModel(QObject *parent)
    : QAbstractListModel(parent)
{
}

int ShortcutModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;

    return m_shortcuts.count();
}

QVariant ShortcutModel::data(
    const QModelIndex &index,
    int role) const
{
    if (!index.isValid() ||
        index.row() < 0 ||
        index.row() >= m_shortcuts.count())
    {
        return {};
    }

    const Shortcut &shortcut = m_shortcuts.at(index.row());

    switch (role)
    {
    case NameRole:
        return shortcut.name;

    case TypeRole:
        return shortcut.type;

    case TargetRole:
        return shortcut.target;

    case IconRole:
        return shortcut.icon;

    case Qt::DisplayRole:
        return shortcut.name;

    default:
        return {};
    }
}

QHash<int, QByteArray> ShortcutModel::roleNames() const
{
    return {
        {NameRole, "name"},
        {TypeRole, "type"},
        {TargetRole, "target"},
        {IconRole, "icon"}};
}

int ShortcutModel::count() const
{
    return m_shortcuts.count();
}

QVariantMap ShortcutModel::get(int index) const
{
    if (index < 0 || index >= m_shortcuts.count())
        return {};

    const Shortcut &shortcut = m_shortcuts.at(index);

    return {
        {"name", shortcut.name},
        {"type", shortcut.type},
        {"target", shortcut.target},
        {"icon", shortcut.icon}};
}

bool ShortcutModel::isValidType(const QString &type)
{
    return type == "application" ||
           type == "website" ||
           type == "folder" ||
           type == "file";
}

bool ShortcutModel::addShortcut(
    const QString &name,
    const QString &type,
    const QString &target,
    const QString &icon)
{
    if (name.trimmed().isEmpty() ||
        target.trimmed().isEmpty() ||
        !isValidType(type))
    {
        return false;
    }

    const int newIndex = m_shortcuts.count();

    beginInsertRows(QModelIndex(), newIndex, newIndex);

    m_shortcuts.append({name.trimmed(),
                        type,
                        target.trimmed(),
                        icon});

    endInsertRows();

    emit countChanged();
    emit shortcutsChanged();

    return true;
}

bool ShortcutModel::removeShortcut(int index)
{
    if (index < 0 || index >= m_shortcuts.count())
        return false;

    beginRemoveRows(QModelIndex(), index, index);

    m_shortcuts.removeAt(index);

    endRemoveRows();

    emit countChanged();
    emit shortcutsChanged();

    return true;
}

bool ShortcutModel::updateShortcut(
    int index,
    const QString &name,
    const QString &type,
    const QString &target,
    const QString &icon)
{
    if (index < 0 ||
        index >= m_shortcuts.count() ||
        name.trimmed().isEmpty() ||
        target.trimmed().isEmpty() ||
        !isValidType(type))
    {
        return false;
    }

    m_shortcuts[index] = {
        name.trimmed(),
        type,
        target.trimmed(),
        icon};

    const QModelIndex modelIndex = createIndex(index, 0);

    emit dataChanged(
        modelIndex,
        modelIndex,
        {NameRole, TypeRole, TargetRole, IconRole});

    emit shortcutsChanged();

    return true;
}

void ShortcutModel::clear()
{
    if (m_shortcuts.isEmpty())
        return;

    beginResetModel();

    m_shortcuts.clear();

    endResetModel();

    emit countChanged();
    emit shortcutsChanged();
}

const QList<Shortcut> &ShortcutModel::shortcuts() const
{
    return m_shortcuts;
}

void ShortcutModel::setShortcuts(
    const QList<Shortcut> &shortcuts)
{
    beginResetModel();

    m_shortcuts = shortcuts;

    endResetModel();

    emit countChanged();
    emit shortcutsChanged();
}