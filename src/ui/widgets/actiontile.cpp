#include "ui/widgets/actiontile.h"

#include "ui/fx.h"
#include "ui/theme.h"

#include <QPainter>

ActionTile::ActionTile(const QString &iconPath, const QString &title, const QString &subtitle,
                       QWidget *parent)
    : AnimatedCard(parent)
    , m_iconPath(iconPath)
    , m_title(title)
    , m_subtitle(subtitle)
{
    setClickable(true);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
}

QSize ActionTile::sizeHint() const
{
    return QSize(280, 100);
}

QSize ActionTile::minimumSizeHint() const
{
    return QSize(200, 100);
}

void ActionTile::paintCard(QPainter &painter, const QRectF &card, qreal hover)
{
    painter.setPen(Qt::NoPen);
    painter.setBrush(Theme::card);
    painter.drawRoundedRect(card, 18, 18);

    const QRectF badge(card.left() + 18, card.center().y() - 23, 46, 46);
    painter.setBrush(Theme::lavender);
    painter.drawRoundedRect(badge, 13, 13);
    painter.drawPixmap(QPointF(badge.center().x() - 11, badge.center().y() - 11),
                       Fx::tintedPixmap(m_iconPath, Theme::ink, 22, devicePixelRatioF()));

    const qreal textLeft = badge.right() + 14;
    const qreal textWidth = card.right() - 52 - textLeft;

    painter.setPen(Theme::ink);
    painter.setFont(Theme::heading(16, QFont::DemiBold));
    painter.drawText(QRectF(textLeft, card.center().y() - 22, textWidth, 22),
                     Qt::AlignLeft | Qt::AlignVCenter,
                     painter.fontMetrics().elidedText(m_title, Qt::ElideRight, int(textWidth)));

    painter.setPen(Theme::muted);
    painter.setFont(Theme::body(12));
    painter.drawText(QRectF(textLeft, card.center().y() + 2, textWidth, 20),
                     Qt::AlignLeft | Qt::AlignVCenter,
                     painter.fontMetrics().elidedText(m_subtitle, Qt::ElideRight, int(textWidth)));

    // Arrow: slides to the right as the pointer comes over the tile.
    const qreal tipX = card.right() - 26 + hover * 6;
    const qreal midY = card.center().y();
    QPen pen(Theme::ink, 1.8, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    painter.setPen(pen);
    painter.drawLine(QPointF(tipX - 12, midY), QPointF(tipX, midY));
    painter.drawLine(QPointF(tipX - 5, midY - 5), QPointF(tipX, midY));
    painter.drawLine(QPointF(tipX - 5, midY + 5), QPointF(tipX, midY));
}
