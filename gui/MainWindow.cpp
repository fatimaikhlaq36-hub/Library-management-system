#include "MainWindow.h"
#include "Pages.h"
#include "SampleData.h"
#include "Theme.h"
#include "Widgets.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QScrollArea>
#include <QStackedWidget>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    setWindowTitle("Library Management System");
    setWindowIcon(UI::icon(UI::IconType::Logo, Theme::Gold, 64));
    setMinimumSize(1280, 800);
    resize(1440, 900);

    loadSampleData(library);   // start with demo records so every screen has content

    auto *central = new QWidget;
    auto *h = new QHBoxLayout(central);
    h->setContentsMargins(0, 0, 0, 0);
    h->setSpacing(0);

    auto *content = new QWidget;
    content->setObjectName("ContentArea");
    auto *cl = new QVBoxLayout(content);
    cl->setContentsMargins(0, 0, 0, 0);
    stack = new QStackedWidget;
    cl->addWidget(stack);

    pages << new DashboardPage(library) << new BooksPage(library) << new MembersPage(library)
          << new BorrowPage(library) << new StructuresPage(library);

    for (BasePage *page : pages) {
        auto *scroll = new QScrollArea;
        scroll->setWidget(page);
        scroll->setWidgetResizable(true);
        scroll->setFrameShape(QFrame::NoFrame);
        scroll->setStyleSheet("QScrollArea { background:#F3F5F9; } QScrollArea > QWidget > QWidget { background:#F3F5F9; }");
        stack->addWidget(scroll);

        // Qt signals & slots tie every screen to the main window
        connect(page, &BasePage::dataChanged, this, &MainWindow::refreshAll);
        connect(page, &BasePage::notify, this, [this](bool ok, const QString &msg) { toast->showMessage(ok, msg); });
        connect(page, &BasePage::navigate, this, &MainWindow::showPage);
    }

    h->addWidget(buildSidebar());
    h->addWidget(content, 1);
    setCentralWidget(central);

    toast = new Toast(content);
    refreshAll();
    showPage(0);
}

QWidget *MainWindow::buildSidebar()
{
    auto *side = new QFrame;
    side->setObjectName("Sidebar");
    side->setFixedWidth(250);
    auto *l = new QVBoxLayout(side);
    l->setContentsMargins(18, 24, 18, 20);
    l->setSpacing(6);

    // brand
    auto *brand = new QHBoxLayout;
    brand->setSpacing(12);
    auto *logo = new QLabel;
    logo->setFixedSize(46, 46);
    logo->setAlignment(Qt::AlignCenter);
    logo->setPixmap(UI::icon(UI::IconType::Logo, Theme::Ink, 28).pixmap(28, 28));
    logo->setStyleSheet("background:#F4A93B; border-radius:12px;");
    brand->addWidget(logo);
    auto *bt = new QVBoxLayout;
    bt->setSpacing(0);
    bt->addWidget(UI::label("Library", "BrandTitle"));
    bt->addWidget(UI::label("MANAGEMENT SYSTEM", "BrandSub"));
    brand->addLayout(bt);
    brand->addStretch();
    l->addLayout(brand);
    l->addSpacing(28);

    l->addWidget(UI::label("MENU", "SideSection"));
    l->addSpacing(4);

    struct Nav { QString text; UI::IconType icon; };
    const Nav items[] = {
        {"Dashboard", UI::IconType::Dashboard},
        {"Books", UI::IconType::Books},
        {"Members", UI::IconType::Members},
        {"Borrowing", UI::IconType::Borrow},
        {"Data Structures", UI::IconType::Structures},
    };
    int index = 0;
    for (const Nav &n : items) {
        auto *b = new QPushButton("  " + n.text);
        b->setObjectName("NavButton");
        b->setCheckable(true);
        b->setCursor(Qt::PointingHandCursor);
        b->setIconSize(QSize(20, 20));
        b->setProperty("iconType", int(n.icon));
        connect(b, &QPushButton::clicked, this, [this, index] { showPage(index); });
        navButtons << b;
        l->addWidget(b);
        ++index;
    }

    l->addSpacing(18);
    l->addWidget(UI::label("IN MEMORY", "SideSection"));
    sidebarStats = new QLabel;
    sidebarStats->setObjectName("SideFooter");
    sidebarStats->setWordWrap(true);
    sidebarStats->setStyleSheet("background:#1A2A4C; border-radius:10px; padding:10px 12px; color:#C9D3E6;");
    l->addWidget(sidebarStats);

    l->addStretch();

    auto *reload = new QPushButton("Reload sample data");
    auto *clear = new QPushButton("Clear all records");
    for (QPushButton *b : {reload, clear}) {
        b->setCursor(Qt::PointingHandCursor);
        b->setStyleSheet("QPushButton { background:transparent; color:#9FB0D0; border:1px solid #2B3F69;"
                         " border-radius:8px; padding:7px; font-weight:600; }"
                         "QPushButton:hover { background:#1E3159; color:#FFFFFF; }");
        l->addWidget(b);
    }
    connect(reload, &QPushButton::clicked, this, &MainWindow::reloadSampleData);
    connect(clear, &QPushButton::clicked, this, &MainWindow::clearAllData);

    return side;
}

void MainWindow::showPage(int index)
{
    if (index < 0 || index >= pages.size()) return;
    stack->setCurrentIndex(index);
    for (int i = 0; i < navButtons.size(); ++i) {
        const bool active = (i == index);
        navButtons[i]->setChecked(active);
        const auto type = UI::IconType(navButtons[i]->property("iconType").toInt());
        navButtons[i]->setIcon(UI::icon(type, active ? Theme::Ink : QColor("#C9D3E6"), 20));
    }
    pages[index]->refresh();
}

void MainWindow::refreshAll()
{
    for (BasePage *p : pages)
        p->refresh();
    sidebarStats->setText(QString("<div style='line-height:150%'>Books (SLL) &nbsp;<b style='color:#FFFFFF'>%1</b><br>"
                                  "Members (DLL) &nbsp;<b style='color:#FFFFFF'>%2</b><br>"
                                  "Transactions (CLL) &nbsp;<b style='color:#FFFFFF'>%3</b></div>")
                              .arg(library.books().size())
                              .arg(library.members().size())
                              .arg(library.transactions().size()));
}

void MainWindow::reloadSampleData()
{
    if (QMessageBox::question(this, "Reload sample data",
                              "Replace all current records with the sample books, members and transactions?") !=
        QMessageBox::Yes)
        return;
    loadSampleData(library);
    refreshAll();
    toast->showMessage(true, "Sample data loaded into the three linked lists.");
}

void MainWindow::clearAllData()
{
    if (QMessageBox::question(this, "Clear all records",
                              "Delete every book, member and transaction? All nodes will be freed.") !=
        QMessageBox::Yes)
        return;
    library.clearAll();
    refreshAll();
    toast->showMessage(true, "All lists cleared. Every node was deleted.");
}

void MainWindow::resizeEvent(QResizeEvent *e)
{
    QMainWindow::resizeEvent(e);
    if (toast && toast->isVisible())
        toast->reposition();
}
