#pragma once

#include "ui/modulepage.h"

namespace Ui
{
class LivreursPage;
}

// Module "Gestion des livreurs" - Mohamed Ali Youssfi.
// The screen is designed in livreurspage.ui (Qt Designer).
class LivreursPage : public ModulePage
{
    Q_OBJECT

public:
    explicit LivreursPage(QWidget *parent = nullptr);
    ~LivreursPage() override;

    void activated() override;

private:
    Ui::LivreursPage *ui;
};
