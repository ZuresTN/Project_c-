#pragma once

#include <QWidget>

class QTimer;
class QVariantAnimation;

// Base for the painted cards. Handles the entrance animation (fade + rise)
// and the hover lift; subclasses only draw their content in paintCard().
class AnimatedCard : public QWidget
{
    Q_OBJECT

public:
    explicit AnimatedCard(QWidget *parent = nullptr);

    // Replays the entrance animation after `delayMs`. Stagger the delays of
    // neighbouring cards to get a cascade.
    void playReveal(int delayMs = 0);

    void setClickable(bool clickable);

signals:
    void clicked();

protected:
    // `card` is the rounded rectangle to fill; `hover` goes from 0 to 1.
    virtual void paintCard(QPainter &painter, const QRectF &card, qreal hover) = 0;
    virtual void revealStarted() {}

    void paintEvent(QPaintEvent *event) override;
    void enterEvent(QEnterEvent *event) override;
    void leaveEvent(QEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    void animateHover(qreal target);

    qreal m_reveal = 1.0;
    qreal m_hover = 0.0;
    bool m_clickable = false;
    bool m_pressed = false;
    QVariantAnimation *m_revealAnimation;
    QVariantAnimation *m_hoverAnimation;
    QTimer *m_revealDelay;
};
