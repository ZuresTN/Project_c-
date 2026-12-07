#include "ui/sidebar.h"

#include "ui/fx.h"

#include <QLabel>
#include <QPropertyAnimation>
#include <QPushButton>
#include <QTimer>
#include <QVBoxLayout>

Sidebar::Sidebar(QWidget *parent)
    : QWidget(parent)
    , m_entriesLayout(new QVBoxLayout)
    , m_indicator(new QWidget(this))
    , m_indicatorAnimation(new QPropertyAnimation(m_indicator, "geometry", this))
{
    setObjectName(QStringLiteral("sidebar"));
    setAttribute(Qt::WA_StyledBackground);
    setFixedWidth(232);

    m_indicator->setObjectName(QStringLiteral("navIndicator"));
    m_indicator->setAttribute(Qt::WA_StyledBackground);
    m_indicator->hide();
    m_indicatorAnimation->setDuration(280);
    m_indicatorAnimation->setEasingCurve(QEasingCurve::OutCubic);

    auto *brand = new QLabel(QStringLiteral("<span style=\"color:#8EF5B5\">//</span> SMART DELIVERY"),
                             this);
    brand->setProperty("role", "brand");

    auto *caption = new QLabel(tr("MODULES"), this);
    caption->setProperty("role", "sidebarCaption");

    auto *logout = new QPushButton(tr("Déconnexion"), this);
    logout->setProperty("nav", true);
    logout->setIcon(Fx::navIcon(QStringLiteral(":/icons/logout.svg"), devicePixelRatioF()));
    logout->setIconSize(QSize(20, 20));
    logout->setFixedHeight(46);
    logout->setCursor(Qt::PointingHandCursor);
    connect(logout, &QPushButton::clicked, this, &Sidebar::logoutRequested);

    m_entriesLayout->setSpacing(6);

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(16, 26, 16, 20);
    layout->setSpacing(0);
    layout->addWidget(brand);
    layout->addSpacing(34);
    layout->addWidget(caption);
    layout->addSpacing(10);
    layout->addLayout(m_entriesLayout);
    layout->addStretch();
    layout->addWidget(logout);
}

void Sidebar::addEntry(int id, const QString &iconPath, const QString &text)
{
    auto *button = new QPushButton(QStringLiteral("  ") + text, this);
    button->setProperty("nav", true);
    button->setCheckable(true);
    button->setAutoExclusive(true);
    button->setIcon(Fx::navIcon(iconPath, devicePixelRatioF()));
    button->setIconSize(QSize(20, 20));
    button->setFixedHeight(46);
    button->setCursor(Qt::PointingHandCursor);
    m_entriesLayout->addWidget(button);
    m_buttons.insert(id, button);

    connect(button, &QPushButton::clicked, this, [this, id] {
        if (m_current != id) {
            m_current = id;
            moveIndicator(true);
            emit currentChanged(id);
        }
    });
}

void Sidebar::setCurrent(int id)
{
    QPushButton *button = m_buttons.value(id);
    if (!button || m_current == id) {
        return;
    }
    m_current = id;
    button->setChecked(true);
    moveIndicator(isVisible());
    emit currentChanged(id);
}

void Sidebar::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    moveIndicator(false);
}

void Sidebar::showEvent(QShowEvent *event)
{
    QWidget::showEvent(event);
    // Button geometry is only final once the layout has run.
    QTimer::singleShot(0, this, [this] { moveIndicator(false); });
}

void Sidebar::moveIndicator(bool animated)
{
    QPushButton *button = m_buttons.value(m_current);
    if (!button) {
        m_indicator->hide();
        return;
    }

    const QRect target = button->geometry();
    m_indicatorAnimation->stop();
    m_indicator->lower();
    if (animated && m_indicator->isVisible()) {
        m_indicatorAnimation->setStartValue(m_indicator->geometry());
        m_indicatorAnimation->setEndValue(target);
        m_indicatorAnimation->start();
    } else {
        m_indicator->setGeometry(target);
        m_indicator->show();
    }
}
