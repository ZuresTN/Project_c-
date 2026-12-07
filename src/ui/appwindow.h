#pragma once

#include "core/session.h"

#include <QMainWindow>

class LoginView;
class QStackedWidget;
class ShellView;

// Top-level window: switches between the login screen and the shell.
class AppWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit AppWindow(QWidget *parent = nullptr);

private:
    void openSession(const Session &session);
    void closeSession();

    QStackedWidget *m_root;
    LoginView *m_login;
    ShellView *m_shell = nullptr;
};
