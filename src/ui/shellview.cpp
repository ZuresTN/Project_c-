#include "ui/shellview.h"

#include "core/database.h"
#include "modules/accueil/accueilpage.h"
#include "modules/clients/clientspage.h"
#include "modules/commandes/commandespage.h"
#include "modules/livraisons/livraisonspage.h"
#include "modules/livreurs/livreurspage.h"
#include "modules/reclamations/reclamationspage.h"
#include "ui/fx.h"
#include "ui/sidebar.h"

#include <QDate>
#include <QHBoxLayout>
#include <QLabel>
#include <QLocale>
#include <QStackedWidget>
#include <QVBoxLayout>

ShellView::ShellView(const Session &session, QWidget *parent)
    : QWidget(parent)
    , m_session(session)
    , m_sidebar(new Sidebar(this))
    , m_stack(new QStackedWidget(this))
{
    auto *content = new QWidget(this);
    content->setObjectName(QStringLiteral("shellContent"));
    content->setAttribute(Qt::WA_StyledBackground);

    auto *contentLayout = new QVBoxLayout(content);
    contentLayout->setContentsMargins(0, 0, 0, 0);
    contentLayout->setSpacing(0);
    contentLayout->addWidget(createTopBar());
    contentLayout->addWidget(m_stack, 1);

    auto *layout = new QHBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addWidget(m_sidebar);
    layout->addWidget(content, 1);

    auto *accueil = new AccueilPage(m_session, this);
    addPage(Module::Accueil, QStringLiteral(":/icons/home.svg"), tr("Accueil"), accueil);
    connect(accueil, &AccueilPage::moduleRequested, this,
            [this](Module module) { m_sidebar->setCurrent(int(module)); });

    // One entry per module; a page is only created if the profile may open it.
    struct Entry
    {
        Module module;
        QString icon;
        QString title;
        QString summary;
        QWidget *(*create)(QWidget *);
    };
    const Entry entries[] = {
        {Module::Commandes, QStringLiteral(":/icons/commandes.svg"), tr("Commandes"),
         tr("Créer et suivre les commandes"),
         [](QWidget *parent) -> QWidget * { return new CommandesPage(parent); }},
        {Module::Livraisons, QStringLiteral(":/icons/livraisons.svg"), tr("Livraisons"),
         tr("Planifier et suivre les livraisons"),
         [](QWidget *parent) -> QWidget * { return new LivraisonsPage(parent); }},
        {Module::Clients, QStringLiteral(":/icons/clients.svg"), tr("Clients"),
         tr("Gérer le fichier clients"),
         [](QWidget *parent) -> QWidget * { return new ClientsPage(parent); }},
        {Module::Livreurs, QStringLiteral(":/icons/livreurs.svg"), tr("Livreurs"),
         tr("Gérer les livreurs et leur disponibilité"),
         [](QWidget *parent) -> QWidget * { return new LivreursPage(parent); }},
        {Module::Reclamations, QStringLiteral(":/icons/reclamations.svg"), tr("Réclamations"),
         tr("Traiter les réclamations des clients"),
         [](QWidget *parent) -> QWidget * { return new ReclamationsPage(parent); }},
    };
    for (const Entry &entry : entries) {
        if (!m_session.canAccess(entry.module)) {
            continue;
        }
        addPage(entry.module, entry.icon, entry.title, entry.create(this));
        accueil->addShortcut(entry.module, entry.icon, entry.title, entry.summary);
    }

    connect(m_sidebar, &Sidebar::currentChanged, this,
            [this](int id) { showModule(Module(id)); });
    connect(m_sidebar, &Sidebar::logoutRequested, this, &ShellView::logoutRequested);

    m_sidebar->setCurrent(int(Module::Accueil));
}

QWidget *ShellView::createTopBar()
{
    auto *bar = new QWidget(this);

    QString today = QLocale(QLocale::French).toString(QDate::currentDate(), "dddd d MMMM yyyy");
    if (!today.isEmpty()) {
        today[0] = today.at(0).toUpper();
    }
    auto *date = new QLabel(today, bar);
    date->setProperty("role", "muted");

    auto *status = new QLabel(bar);
    status->setObjectName(QStringLiteral("dbStatus"));
    if (Database::isOpen()) {
        status->setText(tr("Base de données connectée"));
        status->setProperty("state", "ok");
    } else {
        status->setText(tr("Base de données hors ligne"));
        status->setProperty("state", "off");
        status->setToolTip(Database::lastError());
    }

    auto *avatar = new QLabel(m_session.login.left(1).toUpper(), bar);
    avatar->setObjectName(QStringLiteral("avatar"));
    avatar->setFixedSize(38, 38);
    avatar->setAlignment(Qt::AlignCenter);

    auto *name = new QLabel(QStringLiteral("<b>%1</b>").arg(m_session.login.toHtmlEscaped()), bar);
    auto *role = new QLabel(m_session.roleLabel(), bar);
    role->setProperty("role", "muted");
    auto *identity = new QVBoxLayout;
    identity->setSpacing(0);
    identity->addWidget(name);
    identity->addWidget(role);

    auto *layout = new QHBoxLayout(bar);
    layout->setContentsMargins(28, 16, 28, 0);
    layout->setSpacing(12);
    layout->addWidget(date);
    layout->addStretch();
    layout->addWidget(status);
    layout->addSpacing(8);
    layout->addWidget(avatar);
    layout->addLayout(identity);
    return bar;
}

void ShellView::addPage(Module module, const QString &iconPath, const QString &text,
                        QWidget *page)
{
    m_stack->addWidget(page);
    m_pages.insert(int(module), page);
    m_sidebar->addEntry(int(module), iconPath, text);
}

void ShellView::showModule(Module module)
{
    QWidget *page = m_pages.value(int(module));
    if (!page) {
        return;
    }

    if (m_stack->currentWidget() != page) {
        m_stack->setCurrentWidget(page);
        Fx::fadeSlideIn(page);
    }

    if (auto *modulePage = qobject_cast<ModulePage *>(page)) {
        modulePage->activated();
    } else if (auto *accueil = qobject_cast<AccueilPage *>(page)) {
        accueil->activated();
    }
}
