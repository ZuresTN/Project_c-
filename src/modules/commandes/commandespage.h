#pragma once

#include "ui/modulepage.h"

namespace Ui
{
class CommandesPage;
}

// Module "Gestion des commandes" - Nour Islem Ouni.
// The screen is designed in commandespage.ui (Qt Designer).
class CommandesPage : public ModulePage
{
    Q_OBJECT

public:
    explicit CommandesPage(QWidget *parent = nullptr);
    ~CommandesPage() override;

    void activated() override;

private:
    Ui::CommandesPage *ui;
};
