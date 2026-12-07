#pragma once

#include <QStringList>
#include <QWidget>

class QLabel;
class QTableView;
class StatCard;

// Common frame of a module screen: title, three summary cards and a white
// workspace. Each module subclasses it and builds its screen in workspace().
class ModulePage : public QWidget
{
    Q_OBJECT

public:
    ModulePage(const QString &title, const QString &subtitle, QWidget *parent = nullptr);

    // Called every time the page is shown. Reload the data here, then call
    // the base implementation to replay the card animations.
    virtual void activated();

protected:
    StatCard *card(int index) const; // 0 mint, 1 pink, 2 lavender
    QWidget *workspace() const;

    // Gives an empty table its column titles until a real model is set.
    void setTableHeaders(QTableView *table, const QStringList &headers);
    // Placeholder feedback for actions that are not developed yet.
    void notifyTodo(const QString &feature);

private:
    StatCard *m_cards[3];
    QWidget *m_workspace;
};
