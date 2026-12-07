#pragma once

#include "ui/widgets/animatedcard.h"

#include <QString>

// White clickable tile: icon, title, subtitle and an arrow that slides on hover.
class ActionTile : public AnimatedCard
{
    Q_OBJECT

public:
    ActionTile(const QString &iconPath, const QString &title, const QString &subtitle,
               QWidget *parent = nullptr);

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

protected:
    void paintCard(QPainter &painter, const QRectF &card, qreal hover) override;

private:
    QString m_iconPath;
    QString m_title;
    QString m_subtitle;
};
