#pragma once

#include "ui/modulepage.h"

namespace Ui
{
class LivraisonsPage;
}

// Module "Gestion des livraisons" - Eya Lamine Dit Rafrafi.
// The screen is designed in livraisonspage.ui (Qt Designer).
class LivraisonsPage : public ModulePage
{
    Q_OBJECT

public:
    explicit LivraisonsPage(QWidget *parent = nullptr);
    ~LivraisonsPage() override;

    void activated() override;

private:
    Ui::LivraisonsPage *ui;
};
