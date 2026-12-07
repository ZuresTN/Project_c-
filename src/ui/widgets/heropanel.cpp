#include "ui/widgets/heropanel.h"

#include "ui/theme.h"
#include "ui/widgets/pixelart.h"

#include <QPainter>
#include <QPainterPath>
#include <QVariantAnimation>
#include <QtMath>

HeroPanel::HeroPanel(QWidget *parent)
    : QWidget(parent)
    , m_driveAnimation(new QVariantAnimation(this))
    , m_popAnimation(new QVariantAnimation(this))
    , m_idleAnimation(new QVariantAnimation(this))
{
    setMinimumWidth(420);

    m_driveAnimation->setDuration(950);
    m_driveAnimation->setStartValue(0.0);
    m_driveAnimation->setEndValue(1.0);
    m_driveAnimation->setEasingCurve(QEasingCurve::OutCubic);
    connect(m_driveAnimation, &QVariantAnimation::valueChanged, this,
            [this](const QVariant &value) {
                m_drive = value.toReal();
                update();
            });
    connect(m_driveAnimation, &QVariantAnimation::finished, m_popAnimation,
            [this] { m_popAnimation->start(); });

    m_popAnimation->setDuration(460);
    m_popAnimation->setStartValue(0.0);
    m_popAnimation->setEndValue(1.0);
    m_popAnimation->setEasingCurve(QEasingCurve::OutBack);
    connect(m_popAnimation, &QVariantAnimation::valueChanged, this,
            [this](const QVariant &value) {
                m_pop = value.toReal();
                update();
            });

    m_idleAnimation->setDuration(2600);
    m_idleAnimation->setStartValue(0.0);
    m_idleAnimation->setEndValue(1.0);
    m_idleAnimation->setLoopCount(-1);
    connect(m_idleAnimation, &QVariantAnimation::valueChanged, this,
            [this](const QVariant &value) {
                m_idle = value.toReal();
                update();
            });
}

void HeroPanel::replay()
{
    m_popAnimation->stop();
    m_driveAnimation->stop();
    m_pop = 0.0;
    m_drive = 0.0;
    update();
    m_driveAnimation->start();
}

void HeroPanel::showEvent(QShowEvent *event)
{
    QWidget::showEvent(event);
    replay();
    m_idleAnimation->start();
}

void HeroPanel::hideEvent(QHideEvent *event)
{
    m_idleAnimation->stop();
    QWidget::hideEvent(event);
}

void HeroPanel::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.fillRect(rect(), Theme::lavender);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.setPen(Theme::ink);
    painter.setFont(Theme::heading(15, QFont::Bold));
    painter.drawText(QPointF(32, 44), QStringLiteral("SMART DELIVERY"));

    const QStringList &van = PixelArt::van();
    const qreal unit = qBound(5.0, std::floor(width() / 54.0), 11.0);
    const QSizeF vanSize = PixelArt::size(van, unit);
    const qreal restX = (width() - vanSize.width()) / 2.0;
    const qreal restY = height() * 0.40 - vanSize.height() / 2.0;
    const qreal bob = std::sin(m_idle * 2.0 * M_PI) * unit * 0.35;
    const QPointF vanPos(restX - (1.0 - m_drive) * (restX + vanSize.width()), restY + bob);

    // Motion marks behind the van.
    const qreal pulse = std::sin(m_idle * 4.0 * M_PI) * unit * 0.6;
    painter.setOpacity(m_drive);
    painter.setPen(QPen(Theme::ink, unit * 0.7, Qt::SolidLine, Qt::SquareCap));
    const QPointF origin(vanPos.x() - unit, vanPos.y() - unit);
    painter.drawLine(QPointF(origin.x() - 5 * unit - pulse, origin.y() + 4 * unit),
                     QPointF(origin.x() - 1.5 * unit, origin.y() + 4 * unit));
    painter.drawLine(QPointF(origin.x() - 3.5 * unit - pulse * 0.6, origin.y() - 2.5 * unit - pulse * 0.6),
                     QPointF(origin.x() - unit, origin.y() + 0.5 * unit));
    painter.drawLine(QPointF(origin.x() + 2 * unit, origin.y() - 4 * unit - pulse),
                     QPointF(origin.x() + 2 * unit, origin.y() - unit));
    painter.setOpacity(1.0);

    PixelArt::draw(painter, van, vanPos, unit);

    if (m_pop > 0.0) {
        const QPointF pinkCenter(restX + vanSize.width() * 0.42, restY - unit * 6.5);
        painter.save();
        painter.translate(pinkCenter);
        painter.scale(m_pop, m_pop);
        drawBubble(painter, QRectF(-4.5 * unit, -2.5 * unit, 9 * unit, 5 * unit), Theme::pink,
                   unit, false);
        painter.restore();

        const QPointF blueCenter(restX + vanSize.width() * 0.80, restY - unit * 10.5);
        painter.save();
        painter.translate(blueCenter);
        painter.scale(m_pop, m_pop);
        drawBubble(painter, QRectF(-5.5 * unit, -4 * unit, 11 * unit, 8 * unit),
                   Theme::periwinkle, unit, true);
        painter.restore();
    }

    painter.setOpacity(m_drive);
    const qreal textTop = restY + vanSize.height() + unit * 5 + (1.0 - m_drive) * 14;
    const QRectF titleRect(24, textTop, width() - 48, 110);
    painter.setPen(Theme::ink);
    painter.setFont(Theme::heading(qBound(26, width() / 16, 40), QFont::DemiBold));
    painter.drawText(titleRect, Qt::AlignHCenter | Qt::AlignTop,
                     tr("Chaque colis,\nlivré à l'heure"));
    const QRectF titleBounds = painter.boundingRect(titleRect, Qt::AlignHCenter | Qt::AlignTop,
                                                    tr("Chaque colis,\nlivré à l'heure"));

    QColor soft = Theme::ink;
    soft.setAlphaF(0.75);
    painter.setPen(soft);
    painter.setFont(Theme::body(15));
    painter.drawText(QRectF(24, titleBounds.bottom() + 16, width() - 48, 60),
                     Qt::AlignHCenter | Qt::AlignTop,
                     tr("Commandes, livraisons, clients, livreurs et réclamations\n"
                        "réunis dans une seule application."));
}

void HeroPanel::drawBubble(QPainter &painter, const QRectF &rect, const QColor &fill, qreal unit,
                           bool withCheck) const
{
    QPainterPath shape;
    shape.addRoundedRect(rect, unit * 1.3, unit * 1.3);
    if (withCheck) {
        QPainterPath tail;
        tail.moveTo(rect.left() + 2 * unit, rect.bottom() - unit);
        tail.lineTo(rect.left() + 2 * unit, rect.bottom() + 2.4 * unit);
        tail.lineTo(rect.left() + 5 * unit, rect.bottom() - unit);
        tail.closeSubpath();
        shape = shape.united(tail);
    }

    const QPen outline(Theme::ink, unit * 0.7, Qt::SolidLine, Qt::SquareCap, Qt::MiterJoin);
    painter.setPen(outline);
    painter.setBrush(fill);
    painter.drawPath(shape);

    painter.setBrush(Qt::NoBrush);
    if (withCheck) {
        QPainterPath check;
        check.moveTo(rect.center().x() - 2.4 * unit, rect.center().y());
        check.lineTo(rect.center().x() - 0.6 * unit, rect.center().y() + 1.8 * unit);
        check.lineTo(rect.center().x() + 2.8 * unit, rect.center().y() - 1.8 * unit);
        painter.drawPath(check);
    } else {
        painter.drawLine(QPointF(rect.left() + 2 * unit, rect.center().y() - 0.8 * unit),
                         QPointF(rect.right() - 2 * unit, rect.center().y() - 0.8 * unit));
        painter.drawLine(QPointF(rect.left() + 2 * unit, rect.center().y() + 0.8 * unit),
                         QPointF(rect.right() - 2 * unit, rect.center().y() + 0.8 * unit));
    }
}
