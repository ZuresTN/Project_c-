#include "modules/commandes/commandespage.h"
#include "ui_commandespage.h"

#include "ui/widgets/statcard.h"

CommandesPage::CommandesPage(QWidget *parent)
    : ModulePage(tr("Commandes"), tr("Enregistrer et suivre les commandes des clients."), parent)
    , ui(new Ui::CommandesPage)
{
    ui->setupUi(workspace());

    card(0)->setTitle(tr("Commandes"));
    card(0)->setCaption(tr("Total enregistré"));
    card(1)->setTitle(tr("En livraison"));
    card(1)->setCaption(tr("Commandes en cours d'acheminement"));
    card(2)->setTitle(tr("Chiffre d'affaires"));
    card(2)->setCaption(tr("Commandes livrées ce mois"));

    setTableHeaders(ui->tableView, {tr("N°"), tr("Client"), tr("Date"), tr("Montant"),
                                    tr("Statut"), tr("Adresse de livraison"), tr("Poids")});

    connect(ui->addButton, &QPushButton::clicked, this,
            [this] { notifyTodo(tr("ajout d'une commande")); });
    connect(ui->exportButton, &QPushButton::clicked, this,
            [this] { notifyTodo(tr("facture PDF avec QR code")); });
}

CommandesPage::~CommandesPage()
{
    delete ui;
}

void CommandesPage::activated()
{
    // TODO: load the orders and update the cards, for example
    //       card(0)->setNumber(total);
    ModulePage::activated();
}
