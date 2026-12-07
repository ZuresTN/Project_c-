#include "ui/appwindow.h"

#include "ui/fx.h"
#include "ui/loginview.h"
#include "ui/shellview.h"
#include "ui/widgets/toast.h"

#include <QStackedWidget>

AppWindow::AppWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_root(new QStackedWidget(this))
    , m_login(new LoginView(this))
{
    setWindowTitle(QStringLiteral("Smart Delivery"));
    setMinimumSize(1120, 700);
    resize(1320, 820);

    m_root->addWidget(m_login);
    setCentralWidget(m_root);

    connect(m_login, &LoginView::authenticated, this, &AppWindow::openSession);
}

void AppWindow::openSession(const Session &session)
{
    m_shell = new ShellView(session, this);
    connect(m_shell, &ShellView::logoutRequested, this, &AppWindow::closeSession);

    m_root->addWidget(m_shell);
    m_root->setCurrentWidget(m_shell);
    Fx::fadeSlideIn(m_shell, 380, 0);

    Toast::notify(this, tr("Bienvenue, %1").arg(session.login), Toast::Success);
}

void AppWindow::closeSession()
{
    m_login->reset();
    m_root->setCurrentWidget(m_login);
    Fx::fadeSlideIn(m_login, 380, 0);

    if (m_shell) {
        m_root->removeWidget(m_shell);
        m_shell->deleteLater();
        m_shell = nullptr;
    }
}
