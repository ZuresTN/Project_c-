#include "modules/clients/clientspage.h"
#include "ui_clientspage.h"

#include "ui/widgets/statcard.h"

ClientsPage::ClientsPage(QWidget *parent)
    : ModulePage(tr("Clients"), tr("Centraliser les informations des clients."), parent)
    , ui(new Ui::ClientsPage)
{
    ui->setupUi(workspace());

    card(0)->setTitle(tr("Clients"));
    card(0)->setCaption(tr("Total enregistré"));
    card(1)->setTitle(tr("Villes"));
    card(1)->setCaption(tr("Villes desservies"));
    card(2)->setTitle(tr("Nouveaux"));
    card(2)->setCaption(tr("Inscrits ce mois"));

    setTableHeaders(ui->tableView, {tr("N°"), tr("Nom"), tr("Prénom"), tr("Email"),
                                    tr("Téléphone"), tr("Ville"), tr("Inscription")});

    connect(ui->addButton, &QPushButton::clicked, this,
            [this] { notifyTodo(tr("ajout d'un client")); });
    connect(ui->exportButton, &QPushButton::clicked, this,
            [this] { notifyTodo(tr("export PDF des clients")); });
}

ClientsPage::~ClientsPage()
{
    delete ui;
}

void ClientsPage::activated()
{
    // TODO: load the clients and update the cards, for example
    //       card(0)->setNumber(total);
    ModulePage::activated();
}
