#pragma once

#include <QFrame>

// Short notification that slides in at the bottom right of a window.
//
//     Toast::notify(this, tr("Commande enregistrée"), Toast::Success);
class Toast : public QFrame
{
    Q_OBJECT

public:
    enum Kind { Info, Success, Error };

    // `anchor` can be any widget of the window that should show the toast.
    static void notify(QWidget *anchor, const QString &message, Kind kind = Info);

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    Toast(QWidget *host, const QString &message, Kind kind);
    QPoint restPosition() const;
    void dismiss();
};
