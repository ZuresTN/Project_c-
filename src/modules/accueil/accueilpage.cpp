#include "modules/accueil/accueilpage.h"

#include "core/database.h"
#include "ui/theme.h"
#include "ui/widgets/actiontile.h"
#include "ui/widgets/animatedcard.h"
#include "ui/widgets/pixelart.h"

#include <QCoreApplication>
#include <QGridLayout>
#include <QLabel>
#include <QPainter>
#include <QVBoxLayout>
#include <QVariantAnimation>
#include <QtMath>

namespace
{
// Mint banner inspired by the "upcoming delivery" card of the design.
class SessionCard : public AnimatedCard
{
public:
    SessionCard(const Session &session, QWidget *parent)
        : AnimatedCard(parent)
        , m_session(session)
        , m_lineAnimation(new QVariantAnimation(this))
        , m_idleAnimation(new QVariantAnimation(this))
    {
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);

        m_lineAnimation->setDuration(1100);
        m_lineAnimation->setStartValue(0.0);
        m_lineAnimation->setEndValue(1.0);
        m_lineAnimation->setEasingCurve(QEasingCurve::InOutCubic);
        connect(m_lineAnimation, &QVariantAnimation::valueChanged, this,
                [this](const QVariant &value) {
                    m_line = value.toReal();
                    update();
                });

        m_idleAnimation->setDuration(2800);
        m_idleAnimation->setStartValue(0.0);
        m_idleAnimation->setEndValue(1.0);
        m_idleAnimation->setLoopCount(-1);
        connect(m_idleAnimation, &QVariantAnimation::valueChanged, this,
                [this](const QVariant &value) {
                    m_idle = value.toReal();
                    update();
                });
    }

    QSize sizeHint() const override { return QSize(600, 204); }
    QSize minimumSizeHint() const override { return QSize(420, 204); }

    void setModuleCount(int count)
    {
        m_moduleCount = count;
        update();
    }

protected:
    void revealStarted() override
    {
        m_line = 0.0;
        m_lineAnimation->stop();
        m_lineAnimation->start();
    }

    void showEvent(QShowEvent *event) override
    {
        AnimatedCard::showEvent(event);
        m_idleAnimation->start();
    }

    void hideEvent(QHideEvent *event) override
    {
        m_idleAnimation->stop();
        AnimatedCard::hideEvent(event);
    }

    void paintCard(QPainter &painter, const QRectF &card, qreal) override
    {
        painter.setPen(Qt::NoPen);
        painter.setBrush(Theme::mint);
        painter.drawRoundedRect(card, 18, 18);

        const QRectF content = card.adjusted(26, 20, -26, -20);

        const QStringList &parcel = PixelArt::parcel();
        const qreal unit = 6.0;
        const QSizeF parcelSize = PixelArt::size(parcel, unit);
        const qreal bob = std::sin(m_idle * 2.0 * M_PI) * 3.0;
        PixelArt::draw(painter, parcel,
                       QPointF(content.right() - parcelSize.width(), content.top() + 2 + bob),
                       unit);
        painter.setRenderHint(QPainter::Antialiasing);

        painter.setPen(Theme::ink);
        painter.setFont(Theme::body(13));
        painter.drawText(QRectF(content.left(), content.top(), 400, 20),
                         Qt::AlignLeft | Qt::AlignVCenter,
                         QCoreApplication::translate("AccueilPage", "Session en cours"));

        painter.setFont(Theme::heading(30, QFont::DemiBold));
        painter.drawText(QRectF(content.left(), content.top() + 24, content.width() - 120, 40),
                         Qt::AlignLeft | Qt::AlignVCenter,
                         QCoreApplication::translate("AccueilPage", "Profil %1")
                             .arg(m_session.roleLabel()));

        // Line that draws itself when the card appears.
        const QRectF track(content.left(), content.top() + 84, content.width(), 3);
        QColor trackColor = Theme::ink;
        trackColor.setAlphaF(0.15);
        painter.fillRect(track, trackColor);
        painter.fillRect(QRectF(track.left(), track.top(), track.width() * m_line, 3), Theme::ink);

        const QString database = Database::isOpen()
            ? QCoreApplication::translate("AccueilPage", "Connectée")
            : QCoreApplication::translate("AccueilPage", "Hors ligne");
        const QString columns[3][2] = {
            {QCoreApplication::translate("AccueilPage", "Login"), m_session.login},
            {QCoreApplication::translate("AccueilPage", "Modules accessibles"),
             QString::number(m_moduleCount)},
            {QCoreApplication::translate("AccueilPage", "Base de données"), database},
        };
        const qreal columnWidth = content.width() / 3.0;
        for (int i = 0; i < 3; ++i) {
            const qreal x = content.left() + i * columnWidth;
            painter.setFont(Theme::body(12));
            painter.drawText(QRectF(x, track.bottom() + 14, columnWidth - 8, 18),
                             Qt::AlignLeft | Qt::AlignVCenter, columns[i][0]);
            painter.setFont(Theme::body(15, QFont::DemiBold));
            painter.drawText(QRectF(x, track.bottom() + 34, columnWidth - 8, 22),
                             Qt::AlignLeft | Qt::AlignVCenter, columns[i][1]);
        }
    }

private:
    Session m_session;
    int m_moduleCount = 0;
    qreal m_line = 1.0;
    qreal m_idle = 0.0;
    QVariantAnimation *m_lineAnimation;
    QVariantAnimation *m_idleAnimation;
};
}

AccueilPage::AccueilPage(const Session &session, QWidget *parent)
    : QWidget(parent)
    , m_tilesLayout(new QGridLayout)
{
    auto *title = new QLabel(tr("Bonjour, %1").arg(session.login), this);
    title->setProperty("role", "h1");
    auto *subtitle = new QLabel(tr("Voici votre espace Smart Delivery."), this);
    subtitle->setProperty("role", "muted");

    auto *sessionCard = new SessionCard(session, this);
    sessionCard->setObjectName(QStringLiteral("sessionCard"));
    m_cards.append(sessionCard);

    auto *shortcutsTitle = new QLabel(tr("Accès rapide"), this);
    shortcutsTitle->setProperty("role", "h2");

    m_tilesLayout->setSpacing(6);
    m_tilesLayout->setContentsMargins(0, 0, 0, 0);

    auto *headerLayout = new QVBoxLayout;
    headerLayout->setContentsMargins(6, 0, 6, 0);
    headerLayout->setSpacing(2);
    headerLayout->addWidget(title);
    headerLayout->addWidget(subtitle);

    auto *shortcutsHeader = new QVBoxLayout;
    shortcutsHeader->setContentsMargins(6, 0, 6, 0);
    shortcutsHeader->addWidget(shortcutsTitle);

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(22, 20, 22, 24);
    layout->setSpacing(0);
    layout->addLayout(headerLayout);
    layout->addSpacing(12);
    layout->addWidget(sessionCard);
    layout->addSpacing(18);
    layout->addLayout(shortcutsHeader);
    layout->addSpacing(6);
    layout->addLayout(m_tilesLayout);
    layout->addStretch();
}

void AccueilPage::addShortcut(Module module, const QString &iconPath, const QString &title,
                              const QString &subtitle)
{
    auto *tile = new ActionTile(iconPath, title, subtitle, this);
    const int index = m_cards.size() - 1;
    m_tilesLayout->addWidget(tile, index / 3, index % 3);
    for (int column = 0; column < 3; ++column) {
        m_tilesLayout->setColumnStretch(column, 1);
    }
    m_cards.append(tile);
    connect(tile, &ActionTile::clicked, this, [this, module] { emit moduleRequested(module); });

    static_cast<SessionCard *>(m_cards.first())->setModuleCount(index + 1);
}

void AccueilPage::activated()
{
    for (int i = 0; i < m_cards.size(); ++i) {
        m_cards.at(i)->playReveal(i * 70);
    }
}
