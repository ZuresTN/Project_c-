#pragma once

#include <QColor>
#include <QIcon>
#include <QPixmap>
#include <QString>

class QWidget;

// Shared motion and drawing helpers.
namespace Fx
{
// Fades a widget in while it slides up by `dy` pixels. Use it on one widget
// at a time: Qt does not support a graphics effect nested inside another.
void fadeSlideIn(QWidget *widget, int durationMs = 320, int dy = 18);

// Quick horizontal shake, for rejected input.
void shake(QWidget *widget);

// Renders an SVG resource in a single colour.
QPixmap tintedPixmap(const QString &svgPath, const QColor &color, int size, qreal devicePixelRatio);

// Icon for a checkable sidebar button: light when off, dark when checked.
QIcon navIcon(const QString &svgPath, qreal devicePixelRatio);
}
