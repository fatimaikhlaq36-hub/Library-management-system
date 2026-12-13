#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "../core/Library.h"

class BasePage;
class QLabel;
class QPushButton;
class QStackedWidget;
class Toast;

// ---------------------------------------------------------------------------
//  Main window: navy sidebar on the left, the five screens in a
//  QStackedWidget on the right, and a floating toast for messages.
//  It owns the single Library object shared by all screens.
// ---------------------------------------------------------------------------
class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    void showPage(int index);
    int pageCount() const { return pages.size(); }

protected:
    void resizeEvent(QResizeEvent *e) override;

private slots:
    void refreshAll();
    void reloadSampleData();
    void clearAllData();

private:
    QWidget *buildSidebar();

    Library library;
    QStackedWidget *stack;
    QList<BasePage *> pages;
    QList<QPushButton *> navButtons;
    QLabel *sidebarStats;
    Toast *toast;
};

#endif // MAINWINDOW_H
