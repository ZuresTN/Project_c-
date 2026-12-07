#include "modules/livraisons/livraisonspage.h"
#include "ui_livraisonspage.h"

#include "ui/widgets/statcard.h"

LivraisonsPage::LivraisonsPage(QWidget *parent)
    : ModulePage(tr("Livraisons"), tr("Suivre les livraisons, leurs statuts et leurs délais."),
                 parent)
    , ui(new Ui::LivraisonsPage)
{
    ui->setupUi(workspace());

    card(0)->setTitle(tr("Livraisons"));
    card(0)->setCaption(tr("Total enregistré"));
    card(1)->setTitle(tr("En cours"));
    card(1)->setCaption(tr("Affectées ou en route"));
    card(2)->setTitle(tr("Taux de retard"));
    card(2)->setCaption(tr("Sur les livraisons livrées"));

    setTableHeaders(ui->tableView, {tr("N°"), tr("Code de suivi"), tr("Commande"), tr("Livreur"),
                                    tr("Date prévue"), tr("Date effective"), tr("Statut")});

    connect(ui->addButton, &QPushButton::clicked, this,
            [this] { notifyTodo(tr("ajout d'une livraison")); });
    connect(ui->exportButton, &QPushButton::clicked, this,
            [this] { notifyTodo(tr("QR code de suivi")); });
}

LivraisonsPage::~LivraisonsPage()
{
    delete ui;
}

void LivraisonsPage::activated()
{
    // TODO: load the deliveries and update the cards, for example
    //       card(2)->setNumber(lateRate, 1, " %");
    // A Livreur profile must only see its own deliveries (rule RG13).
    ModulePage::activated();
}
