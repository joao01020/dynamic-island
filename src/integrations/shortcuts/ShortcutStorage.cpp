#include "ShortcutStorage.h"
#include "ShortcutModel.h"

#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>
#include <QSaveFile>
#include <QStandardPaths>
#include <QDebug>

ShortcutStorage::ShortcutStorage(
    ShortcutModel *model,
    QObject *parent)
    : QObject(parent),
      m_model(model)
{
    m_filePath = storageDirectory() + "/shortcuts.json";

    if (!m_model)
    {
        qWarning() << "ShortcutStorage: model is null.";
        return;
    }

    connect(
        m_model,
        &ShortcutModel::shortcutsChanged,
        this,
        [this]()
        {
            if (!m_loading)
                save();
        });

    load();
}

QString ShortcutStorage::storageDirectory() const
{
    return QStandardPaths::writableLocation(
        QStandardPaths::AppConfigLocation);
}

QString ShortcutStorage::filePath() const
{
    return m_filePath;
}

bool ShortcutStorage::load()
{
    if (!m_model)
        return false;

    QFile file(m_filePath);

    if (!file.exists())
    {
        qInfo() << "Shortcut storage does not exist yet:"
                << m_filePath;

        return true;
    }

    if (!file.open(QIODevice::ReadOnly))
    {
        qWarning() << "Could not open shortcut storage:"
                   << file.errorString();

        return false;
    }

    const QByteArray data = file.readAll();
    file.close();

    QJsonParseError parseError;

    const QJsonDocument document =
        QJsonDocument::fromJson(data, &parseError);

    if (parseError.error != QJsonParseError::NoError ||
        !document.isObject())
    {
        qWarning() << "Invalid shortcut JSON:"
                   << parseError.errorString();

        return false;
    }

    const QJsonObject root = document.object();

    if (root.value("version").toInt(-1) != 1 ||
        !root.value("shortcuts").isArray())
    {
        qWarning() << "Unsupported shortcut storage format.";

        return false;
    }

    const QJsonArray shortcutArray =
        root.value("shortcuts").toArray();

    QList<Shortcut> shortcuts;

    for (const QJsonValue &value : shortcutArray)
    {
        if (!value.isObject())
        {
            qWarning() << "Invalid shortcut entry.";
            return false;
        }

        const QJsonObject object = value.toObject();

        const QString name =
            object.value("name").toString().trimmed();

        const QString type =
            object.value("type").toString();

        const QString target =
            object.value("target").toString().trimmed();

        const QString icon =
            object.value("icon").toString();

        const bool validType =
            type == "application" ||
            type == "website" ||
            type == "folder" ||
            type == "file";

        if (name.isEmpty() ||
            target.isEmpty() ||
            !validType ||
            !object.value("name").isString() ||
            !object.value("type").isString() ||
            !object.value("target").isString() ||
            !object.value("icon").isString())
        {
            qWarning() << "Invalid shortcut data. "
                          "The existing storage was not modified.";

            return false;
        }

        shortcuts.append({name,
                          type,
                          target,
                          icon});
    }

    m_loading = true;
    m_model->setShortcuts(shortcuts);
    m_loading = false;

    qInfo() << "Loaded" << shortcuts.count()
            << "shortcuts from" << m_filePath;

    return true;
}

bool ShortcutStorage::save()
{
    if (!m_model)
        return false;

    const QString directory = storageDirectory();

    if (directory.isEmpty() ||
        !QDir().mkpath(directory))
    {
        qWarning() << "Could not create shortcut storage directory:"
                   << directory;

        return false;
    }

    QJsonArray shortcutArray;

    for (const Shortcut &shortcut : m_model->shortcuts())
    {
        QJsonObject object;

        object.insert("name", shortcut.name);
        object.insert("type", shortcut.type);
        object.insert("target", shortcut.target);
        object.insert("icon", shortcut.icon);

        shortcutArray.append(object);
    }

    QJsonObject root;

    root.insert("version", 1);
    root.insert("shortcuts", shortcutArray);

    const QJsonDocument document(root);

    QSaveFile file(m_filePath);

    if (!file.open(QIODevice::WriteOnly))
    {
        qWarning() << "Could not write shortcut storage:"
                   << file.errorString();

        return false;
    }

    const QByteArray data =
        document.toJson(QJsonDocument::Indented);

    if (file.write(data) != data.size())
    {
        qWarning() << "Could not write all shortcut data:"
                   << file.errorString();

        file.cancelWriting();
        return false;
    }

    if (!file.commit())
    {
        qWarning() << "Could not commit shortcut storage:"
                   << file.errorString();

        return false;
    }

    qInfo() << "Saved" << m_model->count()
            << "shortcuts to" << m_filePath;

    return true;
}