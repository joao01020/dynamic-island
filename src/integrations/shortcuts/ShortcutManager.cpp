
#include "ShortcutManager.h"
#include "ShortcutModel.h"

#include <QDesktopServices>
#include <QUrl>
#include <QVariantMap>

ShortcutManager::ShortcutManager(
    ShortcutModel *model,
    QObject *parent)
    : QObject(parent),
      m_model(model)
{
}

bool ShortcutManager::addShortcut(
    const QString &name,
    const QString &type,
    const QString &target,
    const QString &icon)
{
  if (!m_model)
    return false;

  return m_model->addShortcut(
      name,
      type,
      target,
      icon);
}

bool ShortcutManager::openShortcut(int index)
{
  if (!m_model)
    return false;

  const QVariantMap shortcut = m_model->get(index);

  if (shortcut.isEmpty())
    return false;

  const QString type = shortcut.value("type").toString();
  const QString target = shortcut.value("target").toString();

  if (type != "website" || target.isEmpty())
    return false;

  const QUrl url = QUrl::fromUserInput(target);

  if (!url.isValid())
    return false;

  return QDesktopServices::openUrl(url);
}
