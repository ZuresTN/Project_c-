#include "ui/modulepage.h"

#include "ui/theme.h"
#include "ui/widgets/statcard.h"
#include "ui/widgets/toast.h"

#include <QFrame>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QStandardItemModel>
#include <QTableView>
#include <QVBoxLayout>

ModulePage::ModulePage(const QString &title, const QString &subtitle, QWidget *parent)
    : QWidget(parent)
    , m_workspace(new QWidget(this))
{
    auto *titleLabel = new QLabel(title, this);
    titleLabel->setProperty("role", "h1");
    auto *subtitleLabel = new QLabel(subtitle, this);
    subtitleLabel->setProperty("role", "muted");

    const QColor accents[3] = {Theme::mint, Theme::pink, Theme::lavender};
    auto *cardsLayout = new QHBoxLayout;
    cardsLayout->setSpacing(6);
    cardsLayout->setContentsMargins(0, 0, 0, 0);
    for (int i = 0; i < 3; ++i) {
        m_cards[i] = new StatCard(this);
        m_cards[i]->setAccent(accents[i]);
        cardsLayout->addWidget(m_cards[i]);
    }

    auto *workspaceCard = new QFrame(this);
    workspaceCard->setObjectName(QStringLiteral("card"));
    auto *workspaceLayout = new QVBoxLayout(workspaceCard);
    workspaceLayout->setContentsMargins(22, 22, 22, 18);
    workspaceLayout->addWidget(m_workspace);

    auto *layout = new QVBoxLayout(this);
    // The cards keep a 6 px margin for their hover lift, hence the offsets.
    layout->setContentsMargins(22, 20, 22, 24);
    layout->setSpacing(0);
    auto *headerLayout = new QVBoxLayout;
    headerLayout->setContentsMargins(6, 0, 6, 0);
    headerLayout->setSpacing(2);
    headerLayout->addWidget(titleLabel);
    headerLayout->addWidget(subtitleLabel);
    layout->addLayout(headerLayout);
    layout->addSpacing(12);
    layout->addLayout(cardsLayout);
    layout->addSpacing(8);
    auto *workspaceRow = new QHBoxLayout;
    workspaceRow->setContentsMargins(6, 0, 6, 0);
    workspaceRow->addWidget(workspaceCard);
    layout->addLayout(workspaceRow, 1);
}

void ModulePage::activated()
{
    for (int i = 0; i < 3; ++i) {
        m_cards[i]->playReveal(i * 90);
    }
}

StatCard *ModulePage::card(int index) const
{
    return m_cards[qBound(0, index, 2)];
}

QWidget *ModulePage::workspace() const
{
    return m_workspace;
}

void ModulePage::setTableHeaders(QTableView *table, const QStringList &headers)
{
    auto *model = new QStandardItemModel(0, headers.size(), table);
    model->setHorizontalHeaderLabels(headers);
    table->setModel(model);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->horizontalHeader()->setHighlightSections(false);
    table->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    table->verticalHeader()->hide();
}

void ModulePage::notifyTodo(const QString &feature)
{
    Toast::notify(this, tr("À développer : %1").arg(feature), Toast::Info);
}
