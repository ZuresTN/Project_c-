#include "ui/widgets/animatedcard.h"

#include "ui/theme.h"

#include <QMouseEvent>
#include <QPainter>
#include <QTimer>
#include <QVariantAnimation>

namespace
{
const qreal kMargin = 6.0; // room around the card for the lift and its shadow
const qreal kLift = 4.0;
const qreal kRise = 16.0;
}

AnimatedCard::AnimatedCard(QWidget *parent)
    : QWidget(parent)
    , m_revealAnimation(new QVariantAnimation(this))
    , m_hoverAnimation(new QVariantAnimation(this))
    , m_revealDelay(new QTimer(this))
{
    m_revealAnimation->setDuration(420);
    m_revealAnimation->setStartValue(0.0);
    m_revealAnimation->setEndValue(1.0);
    m_revealAnimation->setEasingCurve(QEasingCurve::OutCubic);
    connect(m_revealAnimation, &QVariantAnimation::valueChanged, this,
            [this](const QVariant &value) {
                m_reveal = value.toReal();
                update();
            });

    m_hoverAnimation->setDuration(160);
    m_hoverAnimation->setEasingCurve(QEasingCurve::OutCubic);
    connect(m_hoverAnimation, &QVariantAnimation::valueChanged, this,
            [this](const QVariant &value) {
                m_hover = value.toReal();
                update();
            });

    m_revealDelay->setSingleShot(true);
    connect(m_revealDelay, &QTimer::timeout, this, [this] {
        m_revealAnimation->start();
        revealStarted();
    });
}

void AnimatedCard::playReveal(int delayMs)
{
    m_revealAnimation->stop();
    m_reveal = 0.0;
    update();
    m_revealDelay->start(qMax(0, delayMs));
}

void AnimatedCard::setClickable(bool clickable)
{
    m_clickable = clickable;
    setCursor(clickable ? Qt::PointingHandCursor : Qt::ArrowCursor);
}

void AnimatedCard::paintEvent(QPaintEvent *)
{
    if (m_reveal <= 0.0) {
        return;
    }

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setOpacity(m_reveal);

    QRectF card = QRectF(rect()).adjusted(kMargin, kMargin, -kMargin, -kMargin);
    card.translate(0, (1.0 - m_reveal) * kRise - m_hover * kLift);

    if (m_hover > 0.0) {
        painter.setPen(Qt::NoPen);
        for (int i = 3; i >= 1; --i) {
            QColor shadow = Theme::ink;
            shadow.setAlphaF(0.035 * m_hover);
            painter.setBrush(shadow);
            painter.drawRoundedRect(card.translated(0, kLift * m_hover + i).adjusted(-i, 0, i, 0),
                                    18, 18);
        }
    }

    paintCard(painter, card, m_hover);
}

void AnimatedCard::enterEvent(QEnterEvent *event)
{
    animateHover(1.0);
    QWidget::enterEvent(event);
}

void AnimatedCard::leaveEvent(QEvent *event)
{
    m_pressed = false;
    animateHover(0.0);
    QWidget::leaveEvent(event);
}

void AnimatedCard::mousePressEvent(QMouseEvent *event)
{
    if (m_clickable && event->button() == Qt::LeftButton) {
        m_pressed = true;
        animateHover(0.35);
    }
    QWidget::mousePressEvent(event);
}

void AnimatedCard::mouseReleaseEvent(QMouseEvent *event)
{
    if (m_clickable && m_pressed && event->button() == Qt::LeftButton) {
        m_pressed = false;
        if (rect().contains(event->position().toPoint())) {
            animateHover(1.0);
            emit clicked();
        }
    }
    QWidget::mouseReleaseEvent(event);
}

void AnimatedCard::animateHover(qreal target)
{
    m_hoverAnimation->stop();
    m_hoverAnimation->setStartValue(m_hover);
    m_hoverAnimation->setEndValue(target);
    m_hoverAnimation->start();
}
