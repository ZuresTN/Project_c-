#pragma once

#include <QHash>
#include <QWidget>

class QPropertyAnimation;
class QPushButton;
class QVBoxLayout;

// Dark navigation column. A white tile slides to the selected entry.
class Sidebar : public QWidget
{
    Q_OBJECT

public:
    explicit Sidebar(QWidget *parent = nullptr);

    void addEntry(int id, const QString &iconPath, const QString &text);
    void setCurrent(int id);

signals:
    void currentChanged(int id);
    void logoutRequested();

protected:
    void resizeEvent(QResizeEvent *event) override;
    void showEvent(QShowEvent *event) override;

private:
    void moveIndicator(bool animated);

    QVBoxLayout *m_entriesLayout;
    QWidget *m_indicator;
    QPropertyAnimation *m_indicatorAnimation;
    QHash<int, QPushButton *> m_buttons;
    int m_current = -1;
};
