#pragma once

#include "core/session.h"

#include <QHash>
#include <QWidget>

class QStackedWidget;
class Sidebar;

// Application frame shown after login: sidebar, top bar and module pages.
class ShellView : public QWidget
{
    Q_OBJECT

public:
    explicit ShellView(const Session &session, QWidget *parent = nullptr);

signals:
    void logoutRequested();

private:
    QWidget *createTopBar();
    void addPage(Module module, const QString &iconPath, const QString &text, QWidget *page);
    void showModule(Module module);

    Session m_session;
    Sidebar *m_sidebar;
    QStackedWidget *m_stack;
    QHash<int, QWidget *> m_pages;
};
