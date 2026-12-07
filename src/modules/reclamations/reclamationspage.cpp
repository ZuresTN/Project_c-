#include "modules/reclamations/reclamationspage.h"
#include "ui_reclamationspage.h"

#include "ui/widgets/statcard.h"

ReclamationsPage::ReclamationsPage(QWidget *parent)
    : ModulePage(tr("Réclamations"), tr("Traiter les réclamations et conserver les réponses."),
                 parent)
    , ui(new Ui::ReclamationsPage)
{
    ui->setupUi(workspace());

    card(0)->setTitle(tr("Réclamations"));
    card(0)->setCaption(tr("Total enregistré"));
    card(1)->setTitle(tr("Ouvertes"));
    card(1)->setCaption(tr("En attente de traitement"));
    card(2)->setTitle(tr("Résolues"));
    card(2)->setCaption(tr("Réclamations clôturées"));

    setTableHeaders(ui->tableView, {tr("N°"), tr("Client"), tr("Commande"), tr("Date"),
                                    tr("Objet"), tr("Type"), tr("Priorité"), tr("Statut")});

    connect(ui->addButton, &QPushButton::clicked, this,
            [this] { notifyTodo(tr("ajout d'une réclamation")); });
    connect(ui->exportButton, &QPushButton::clicked, this,
            [this] { notifyTodo(tr("export PDF des réclamations")); });
}

ReclamationsPage::~ReclamationsPage()
{
    delete ui;
}

void ReclamationsPage::activated()
{
    // TODO: load the complaints and update the cards, for example
    //       card(0)->setNumber(total);
    ModulePage::activated();
}
