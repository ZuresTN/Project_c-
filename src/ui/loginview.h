#pragma once

#include "core/session.h"

#include <QWidget>

class HeroPanel;
class QFrame;
class QLabel;
class QLineEdit;
class QPushButton;

// Shared login screen: illustration on the left, form on the right.
class LoginView : public QWidget
{
    Q_OBJECT

public:
    explicit LoginView(QWidget *parent = nullptr);

    // Clears the form, for example after a logout.
    void reset();

signals:
    void authenticated(const Session &session);

private:
    void submit();

    HeroPanel *m_hero;
    QFrame *m_formCard;
    QLineEdit *m_loginEdit;
    QLineEdit *m_passwordEdit;
    QLabel *m_errorLabel;
    QPushButton *m_submitButton;
};
