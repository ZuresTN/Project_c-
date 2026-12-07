#pragma once

#include <QPointF>
#include <QSizeF>
#include <QStringList>

class QPainter;

// Small bitmaps drawn as square "pixels". One character per pixel:
//   #  black      W  white      G  mint      K  dark glass
//   P  pink       L  lavender   .  transparent
namespace PixelArt
{
const QStringList &van();
const QStringList &parcel();

QSizeF size(const QStringList &art, qreal pixel);
void draw(QPainter &painter, const QStringList &art, const QPointF &topLeft, qreal pixel);
}
