#pragma once

#include "ui/modulepage.h"

namespace Ui
{
class ClientsPage;
}

// Module "Gestion des clients" - Ismail Farhati.
// The screen is designed in clientspage.ui (Qt Designer).
class ClientsPage : public ModulePage
{
    Q_OBJECT

public:
    explicit ClientsPage(QWidget *parent = nullptr);
    ~ClientsPage() override;

    void activated() override;

private:
    Ui::ClientsPage *ui;
};
