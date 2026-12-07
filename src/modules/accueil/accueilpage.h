#pragma once

#include "core/session.h"

#include <QList>
#include <QWidget>

class AnimatedCard;
class QGridLayout;

// Home screen: session summary and shortcuts to the modules of the profile.
class AccueilPage : public QWidget
{
    Q_OBJECT

public:
    explicit AccueilPage(const Session &session, QWidget *parent = nullptr);

    // Adds a shortcut tile; call once per module the profile can open.
    void addShortcut(Module module, const QString &iconPath, const QString &title,
                     const QString &subtitle);

    void activated();

signals:
    void moduleRequested(Module module);

private:
    QList<AnimatedCard *> m_cards;
    QGridLayout *m_tilesLayout;
};
