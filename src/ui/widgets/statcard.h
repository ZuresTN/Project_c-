#pragma once

#include "ui/widgets/animatedcard.h"

#include <QColor>
#include <QString>

// Coloured summary card: a title, one big value and a caption.
//
//     card->setTitle(tr("Commandes"));
//     card->setNumber(128);                  // counts up to 128
//     card->setNumber(1520.5, 2, " DT");     // 1 520,50 DT
//     card->setProgress(0.4);                // optional line, 0 to 1
class StatCard : public AnimatedCard
{
    Q_OBJECT

public:
    explicit StatCard(QWidget *parent = nullptr);

    void setTitle(const QString &title);
    void setCaption(const QString &caption);
    void setAccent(const QColor &accent);

    // Shows fixed text, for example a dash while there is no data.
    void setText(const QString &text);
    // Shows a number and animates from the previous one.
    void setNumber(double value, int decimals = 0, const QString &suffix = QString());
    // Shows a progress line under the value; a negative fraction hides it.
    void setProgress(qreal fraction);

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

protected:
    void paintCard(QPainter &painter, const QRectF &card, qreal hover) override;
    void revealStarted() override;

private:
    QString m_title;
    QString m_caption;
    QString m_text;
    QString m_suffix;
    QColor m_accent;
    double m_number = 0.0;
    int m_decimals = 0;
    bool m_numeric = false;
    qreal m_progress = 0.0;
    qreal m_progressTarget = -1.0;
    QVariantAnimation *m_numberAnimation;
    QVariantAnimation *m_progressAnimation;
};
