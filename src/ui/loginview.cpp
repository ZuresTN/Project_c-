#include "ui/loginview.h"

#include "core/authservice.h"
#include "ui/fx.h"
#include "ui/widgets/heropanel.h"

#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>

LoginView::LoginView(QWidget *parent)
    : QWidget(parent)
    , m_hero(new HeroPanel(this))
    , m_formCard(new QFrame(this))
    , m_loginEdit(new QLineEdit(this))
    , m_passwordEdit(new QLineEdit(this))
    , m_errorLabel(new QLabel(this))
    , m_submitButton(new QPushButton(tr("Se connecter"), this))
{
    auto *formPanel = new QWidget(this);
    formPanel->setObjectName(QStringLiteral("loginFormPanel"));
    formPanel->setAttribute(Qt::WA_StyledBackground);

    m_formCard->setObjectName(QStringLiteral("card"));
    m_formCard->setFixedWidth(400);

    auto *title = new QLabel(tr("Connexion"), m_formCard);
    title->setProperty("role", "h1");
    auto *subtitle = new QLabel(tr("Identifiez-vous pour accéder à vos modules."), m_formCard);
    subtitle->setProperty("role", "muted");
    subtitle->setWordWrap(true);

    auto *loginLabel = new QLabel(tr("Login"), m_formCard);
    m_loginEdit->setPlaceholderText(tr("Votre identifiant"));
    auto *passwordLabel = new QLabel(tr("Mot de passe"), m_formCard);
    m_passwordEdit->setPlaceholderText(tr("Votre mot de passe"));
    m_passwordEdit->setEchoMode(QLineEdit::Password);

    m_errorLabel->setProperty("role", "error");
    m_errorLabel->setWordWrap(true);
    m_errorLabel->setMinimumHeight(20);

    m_submitButton->setProperty("variant", "primary");
    m_submitButton->setCursor(Qt::PointingHandCursor);
    m_submitButton->setMinimumHeight(46);

    // Template only: remove this hint with the stub in core/authservice.cpp.
    auto *hint = new QLabel(tr("Version template : logins de démonstration admin, dispatcher "
                               "ou livreur. Le mot de passe n'est pas vérifié."),
                            m_formCard);
    hint->setProperty("role", "muted");
    hint->setWordWrap(true);

    auto *cardLayout = new QVBoxLayout(m_formCard);
    cardLayout->setContentsMargins(32, 32, 32, 28);
    cardLayout->setSpacing(6);
    cardLayout->addWidget(title);
    cardLayout->addWidget(subtitle);
    cardLayout->addSpacing(18);
    cardLayout->addWidget(loginLabel);
    cardLayout->addWidget(m_loginEdit);
    cardLayout->addSpacing(8);
    cardLayout->addWidget(passwordLabel);
    cardLayout->addWidget(m_passwordEdit);
    cardLayout->addSpacing(4);
    cardLayout->addWidget(m_errorLabel);
    cardLayout->addSpacing(4);
    cardLayout->addWidget(m_submitButton);
    cardLayout->addSpacing(12);
    cardLayout->addWidget(hint);

    auto *panelLayout = new QVBoxLayout(formPanel);
    panelLayout->addStretch();
    panelLayout->addWidget(m_formCard, 0, Qt::AlignHCenter);
    panelLayout->addStretch();

    auto *layout = new QHBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addWidget(m_hero, 11);
    layout->addWidget(formPanel, 9);

    connect(m_submitButton, &QPushButton::clicked, this, &LoginView::submit);
    connect(m_loginEdit, &QLineEdit::returnPressed, this, &LoginView::submit);
    connect(m_passwordEdit, &QLineEdit::returnPressed, this, &LoginView::submit);
    connect(m_loginEdit, &QLineEdit::textEdited, m_errorLabel, &QLabel::clear);
    connect(m_passwordEdit, &QLineEdit::textEdited, m_errorLabel, &QLabel::clear);

    setFocusProxy(m_loginEdit);
}

void LoginView::reset()
{
    m_loginEdit->clear();
    m_passwordEdit->clear();
    m_errorLabel->clear();
    m_loginEdit->setFocus();
}

void LoginView::submit()
{
    Session session;
    QString error;
    if (!AuthService::authenticate(m_loginEdit->text(), m_passwordEdit->text(), &session,
                                   &error)) {
        m_errorLabel->setText(error);
        Fx::shake(m_formCard);
        return;
    }

    m_passwordEdit->clear();
    m_errorLabel->clear();
    emit authenticated(session);
}
