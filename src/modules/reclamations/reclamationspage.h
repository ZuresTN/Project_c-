#pragma once

#include "ui/modulepage.h"

namespace Ui
{
class ReclamationsPage;
}

// Module "Gestion des réclamations" - Sahar Romdhani.
// The screen is designed in reclamationspage.ui (Qt Designer).
class ReclamationsPage : public ModulePage
{
    Q_OBJECT

public:
    explicit ReclamationsPage(QWidget *parent = nullptr);
    ~ReclamationsPage() override;

    void activated() override;

private:
    Ui::ReclamationsPage *ui;
};
