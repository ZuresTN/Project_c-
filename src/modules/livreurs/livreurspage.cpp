#include "modules/livreurs/livreurspage.h"
#include "ui_livreurspage.h"

#include "ui/widgets/statcard.h"

LivreursPage::LivreursPage(QWidget *parent)
    : ModulePage(tr("Livreurs"), tr("Gérer les livreurs et leur disponibilité."), parent)
    , ui(new Ui::LivreursPage)
{
    ui->setupUi(workspace());

    card(0)->setTitle(tr("Livreurs"));
    card(0)->setCaption(tr("Total enregistré"));
    card(1)->setTitle(tr("Disponibles"));
    card(1)->setCaption(tr("Prêts à être affectés"));
    card(2)->setTitle(tr("Livraisons"));
    card(2)->setCaption(tr("Affectées aux livreurs"));

    setTableHeaders(ui->tableView, {tr("N°"), tr("Nom"), tr("Prénom"), tr("Email"),
                                    tr("Téléphone"), tr("Zone"), tr("Disponibilité"),
                                    tr("Salaire")});

    connect(ui->addButton, &QPushButton::clicked, this,
            [this] { notifyTodo(tr("ajout d'un livreur")); });
    connect(ui->exportButton, &QPushButton::clicked, this,
            [this] { notifyTodo(tr("export PDF des livreurs")); });
}

LivreursPage::~LivreursPage()
{
    delete ui;
}

void LivreursPage::activated()
{
    // TODO: load the couriers and update the cards, for example
    //       card(0)->setNumber(total);
    ModulePage::activated();
}
