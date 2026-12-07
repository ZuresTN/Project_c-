#pragma once

#include <QWidget>

class QVariantAnimation;

// Illustrated half of the login screen: the van drives in, the bubbles pop
// and the van keeps idling.
class HeroPanel : public QWidget
{
    Q_OBJECT

public:
    explicit HeroPanel(QWidget *parent = nullptr);

    void replay();

protected:
    void paintEvent(QPaintEvent *event) override;
    void showEvent(QShowEvent *event) override;
    void hideEvent(QHideEvent *event) override;

private:
    void drawBubble(QPainter &painter, const QRectF &rect, const QColor &fill, qreal unit,
                    bool withCheck) const;

    qreal m_drive = 0.0;
    qreal m_pop = 0.0;
    qreal m_idle = 0.0;
    QVariantAnimation *m_driveAnimation;
    QVariantAnimation *m_popAnimation;
    QVariantAnimation *m_idleAnimation;
};
