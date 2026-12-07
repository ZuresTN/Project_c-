#include "ui/widgets/statcard.h"

#include "ui/theme.h"

#include <QLocale>
#include <QPainter>
#include <QVariantAnimation>

StatCard::StatCard(QWidget *parent)
    : AnimatedCard(parent)
    , m_text(QStringLiteral("—"))
    , m_accent(Theme::mint)
    , m_numberAnimation(new QVariantAnimation(this))
    , m_progressAnimation(new QVariantAnimation(this))
{
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

    m_numberAnimation->setDuration(700);
    m_numberAnimation->setEasingCurve(QEasingCurve::OutCubic);
    connect(m_numberAnimation, &QVariantAnimation::valueChanged, this,
            [this](const QVariant &value) {
                m_number = value.toDouble();
                update();
            });

    m_progressAnimation->setDuration(800);
    m_progressAnimation->setEasingCurve(QEasingCurve::OutCubic);
    connect(m_progressAnimation, &QVariantAnimation::valueChanged, this,
            [this](const QVariant &value) {
                m_progress = value.toReal();
                update();
            });
}

void StatCard::setTitle(const QString &title)
{
    m_title = title;
    update();
}

void StatCard::setCaption(const QString &caption)
{
    m_caption = caption;
    update();
}

void StatCard::setAccent(const QColor &accent)
{
    m_accent = accent;
    update();
}

void StatCard::setText(const QString &text)
{
    m_numberAnimation->stop();
    m_numeric = false;
    m_text = text;
    update();
}

void StatCard::setNumber(double value, int decimals, const QString &suffix)
{
    m_numberAnimation->stop();
    if (!m_numeric) {
        m_number = 0.0;
    }
    m_numeric = true;
    m_decimals = decimals;
    m_suffix = suffix;
    m_numberAnimation->setStartValue(m_number);
    m_numberAnimation->setEndValue(value);
    m_numberAnimation->start();
}

void StatCard::setProgress(qreal fraction)
{
    m_progressAnimation->stop();
    m_progressTarget = fraction < 0.0 ? -1.0 : qMin(fraction, 1.0);
    if (m_progressTarget < 0.0) {
        update();
        return;
    }
    m_progressAnimation->setStartValue(m_progress);
    m_progressAnimation->setEndValue(m_progressTarget);
    m_progressAnimation->start();
}

QSize StatCard::sizeHint() const
{
    return QSize(260, 152);
}

QSize StatCard::minimumSizeHint() const
{
    return QSize(180, 152);
}

void StatCard::revealStarted()
{
    if (m_progressTarget >= 0.0) {
        m_progress = 0.0;
        m_progressAnimation->stop();
        m_progressAnimation->setStartValue(0.0);
        m_progressAnimation->setEndValue(m_progressTarget);
        m_progressAnimation->start();
    }
}

void StatCard::paintCard(QPainter &painter, const QRectF &card, qreal)
{
    painter.setPen(Qt::NoPen);
    painter.setBrush(m_accent);
    painter.drawRoundedRect(card, 18, 18);

    const QRectF content = card.adjusted(20, 16, -20, -16);
    painter.setPen(Theme::ink);

    painter.setFont(Theme::body(13, QFont::DemiBold));
    painter.drawText(QRectF(content.left(), content.top(), content.width(), 20),
                     Qt::AlignLeft | Qt::AlignVCenter,
                     painter.fontMetrics().elidedText(m_title, Qt::ElideRight, int(content.width())));

    const QString value = m_numeric
        ? QLocale(QLocale::French).toString(m_number, 'f', m_decimals) + m_suffix
        : m_text;
    painter.setFont(Theme::heading(32, QFont::Bold));
    painter.drawText(QRectF(content.left(), content.top() + 24, content.width(), 44),
                     Qt::AlignLeft | Qt::AlignVCenter,
                     painter.fontMetrics().elidedText(value, Qt::ElideRight, int(content.width())));

    if (m_progressTarget >= 0.0) {
        const QRectF track(content.left(), content.top() + 76, content.width(), 3);
        QColor trackColor = Theme::ink;
        trackColor.setAlphaF(0.15);
        painter.fillRect(track, trackColor);
        painter.fillRect(QRectF(track.left(), track.top(), track.width() * m_progress, 3),
                         Theme::ink);
    }

    QColor captionColor = Theme::ink;
    captionColor.setAlphaF(0.65);
    painter.setPen(captionColor);
    painter.setFont(Theme::body(12));
    painter.drawText(QRectF(content.left(), content.bottom() - 18, content.width(), 18),
                     Qt::AlignLeft | Qt::AlignVCenter,
                     painter.fontMetrics().elidedText(m_caption, Qt::ElideRight,
                                                      int(content.width())));
}
