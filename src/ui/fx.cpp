#include "ui/fx.h"

#include "ui/theme.h"

#include <QGraphicsOpacityEffect>
#include <QPainter>
#include <QParallelAnimationGroup>
#include <QPropertyAnimation>
#include <QSvgRenderer>
#include <QVariant>
#include <QWidget>

namespace
{
const char *const kAnimationName = "fxAnimation";
const char *const kRestPosition = "fxRestPosition";

// Stops a running Fx animation and puts the widget back where it belongs.
void settle(QWidget *widget)
{
    if (auto *running = widget->findChild<QAbstractAnimation *>(
            QLatin1String(kAnimationName), Qt::FindDirectChildrenOnly)) {
        running->stop();
        delete running;
        widget->move(widget->property(kRestPosition).toPoint());
        widget->setGraphicsEffect(nullptr);
    }
}
}

void Fx::fadeSlideIn(QWidget *widget, int durationMs, int dy)
{
    settle(widget);

    const QPoint rest = widget->pos();
    widget->setProperty(kRestPosition, rest);

    auto *effect = new QGraphicsOpacityEffect(widget);
    effect->setOpacity(0.0);
    widget->setGraphicsEffect(effect);

    auto *group = new QParallelAnimationGroup(widget);
    group->setObjectName(QLatin1String(kAnimationName));

    auto *fade = new QPropertyAnimation(effect, "opacity", group);
    fade->setDuration(durationMs);
    fade->setStartValue(0.0);
    fade->setEndValue(1.0);
    fade->setEasingCurve(QEasingCurve::OutCubic);

    auto *slide = new QPropertyAnimation(widget, "pos", group);
    slide->setDuration(durationMs);
    slide->setStartValue(rest + QPoint(0, dy));
    slide->setEndValue(rest);
    slide->setEasingCurve(QEasingCurve::OutCubic);

    QObject::connect(group, &QAbstractAnimation::finished, widget, [widget, group] {
        widget->setGraphicsEffect(nullptr);
        group->deleteLater();
    });
    group->start();
}

void Fx::shake(QWidget *widget)
{
    settle(widget);

    const QPoint rest = widget->pos();
    widget->setProperty(kRestPosition, rest);

    auto *animation = new QPropertyAnimation(widget, "pos", widget);
    animation->setObjectName(QLatin1String(kAnimationName));
    animation->setDuration(360);
    animation->setKeyValueAt(0.0, rest);
    animation->setKeyValueAt(0.15, rest + QPoint(-10, 0));
    animation->setKeyValueAt(0.35, rest + QPoint(9, 0));
    animation->setKeyValueAt(0.55, rest + QPoint(-6, 0));
    animation->setKeyValueAt(0.75, rest + QPoint(4, 0));
    animation->setKeyValueAt(1.0, rest);
    QObject::connect(animation, &QAbstractAnimation::finished, animation, &QObject::deleteLater);
    animation->start();
}

QPixmap Fx::tintedPixmap(const QString &svgPath, const QColor &color, int size,
                         qreal devicePixelRatio)
{
    const int pixels = qRound(size * devicePixelRatio);
    QPixmap pixmap(pixels, pixels);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    QSvgRenderer renderer(svgPath);
    renderer.render(&painter, QRectF(0, 0, pixels, pixels));
    painter.setCompositionMode(QPainter::CompositionMode_SourceIn);
    painter.fillRect(pixmap.rect(), color);
    painter.end();

    pixmap.setDevicePixelRatio(devicePixelRatio);
    return pixmap;
}

QIcon Fx::navIcon(const QString &svgPath, qreal devicePixelRatio)
{
    QIcon icon;
    icon.addPixmap(tintedPixmap(svgPath, QColor(0xB9, 0xB9, 0xC2), 20, devicePixelRatio),
                   QIcon::Normal, QIcon::Off);
    icon.addPixmap(tintedPixmap(svgPath, QColor(Qt::white), 20, devicePixelRatio),
                   QIcon::Active, QIcon::Off);
    icon.addPixmap(tintedPixmap(svgPath, Theme::ink, 20, devicePixelRatio),
                   QIcon::Normal, QIcon::On);
    icon.addPixmap(tintedPixmap(svgPath, Theme::ink, 20, devicePixelRatio),
                   QIcon::Active, QIcon::On);
    return icon;
}
