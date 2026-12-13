// ===========================================================================
//  Main Dashboard: summary counters, collection chart, recent activity.
// ===========================================================================
#include "Pages.h"
#include "Theme.h"
#include "Widgets.h"

#include <QDate>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>

static QLabel *structureChip(const QColor &accent, const QColor &soft)
{
    auto *l = new QLabel;
    l->setStyleSheet(QString("background:%1; color:%2; border-radius:10px; padding:12px 14px; font-weight:600;")
                         .arg(soft.name(), accent.darker(125).name()));
    l->setWordWrap(true);
    return l;
}

DashboardPage::DashboardPage(Library &library, QWidget *parent) : BasePage(library, parent)
{
    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(32, 28, 32, 28);
    root->setSpacing(20);
    root->addWidget(UI::pageHeader("Dashboard", "An overview of the library: books, members and borrowing activity."));

    // ---------------- stat cards ----------------
    auto *stats = new QHBoxLayout;
    stats->setSpacing(18);
    booksCard = new StatCard("Book titles", UI::IconType::Books, Theme::Teal, Theme::TealSoft);
    membersCard = new StatCard("Registered members", UI::IconType::Members, Theme::Indigo, Theme::IndigoSoft);
    issuedCard = new StatCard("Books issued", UI::IconType::Borrow, Theme::Amber, Theme::AmberSoft);
    availableCard = new StatCard("Copies available", UI::IconType::Dashboard, Theme::Green, Theme::GreenSoft);
    stats->addWidget(booksCard);
    stats->addWidget(membersCard);
    stats->addWidget(issuedCard);
    stats->addWidget(availableCard);
    root->addLayout(stats);

    // ---------------- middle row ----------------
    auto *mid = new QHBoxLayout;
    mid->setSpacing(18);

    auto *chartCard = UI::card();
    auto *cl = new QVBoxLayout(chartCard);
    cl->setContentsMargins(22, 18, 22, 18);
    cl->addWidget(UI::label("Collection status", "CardTitle"));
    cl->addWidget(UI::label("All copies owned by the library", "CardHint"));
    donut = new DonutChart;
    cl->addWidget(donut, 1);
    chartCard->setMinimumWidth(470);
    mid->addWidget(chartCard, 0);

    auto *recentCard = UI::card();
    auto *rl = new QVBoxLayout(recentCard);
    rl->setContentsMargins(22, 18, 22, 14);
    auto *rhead = new QHBoxLayout;
    auto *rt = new QVBoxLayout;
    rt->setSpacing(0);
    rt->addWidget(UI::label("Recent transactions", "CardTitle"));
    rt->addWidget(UI::label("Latest five nodes of the circular list", "CardHint"));
    rhead->addLayout(rt, 1);
    auto *goBorrow = UI::button("Open borrowing", "secondary");
    rhead->addWidget(goBorrow, 0, Qt::AlignTop);
    rl->addLayout(rhead);
    recentTable = new QTableWidget;
    UI::prepareTable(recentTable, {"Txn", "Book", "Member", "Due", "Status"});
    recentTable->setItemDelegateForColumn(4, new PillDelegate(recentTable));
    recentTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Fixed);
    recentTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    recentTable->setColumnWidth(0, 70);
    recentTable->setColumnWidth(2, 150);
    recentTable->setColumnWidth(3, 110);
    recentTable->setColumnWidth(4, 120);
    recentTable->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    recentTable->setMinimumHeight(40 + 5 * 38);
    recentTable->verticalHeader()->setDefaultSectionSize(38);
    recentTable->setSelectionMode(QAbstractItemView::NoSelection);
    rl->addWidget(recentTable);
    mid->addWidget(recentCard, 1);
    root->addLayout(mid, 1);

    // ---------------- bottom row ----------------
    auto *bottom = new QHBoxLayout;
    bottom->setSpacing(18);

    auto *attentionCard = UI::card();
    auto *al = new QVBoxLayout(attentionCard);
    al->setContentsMargins(22, 18, 22, 14);
    al->addWidget(UI::label("Needs attention", "CardTitle"));
    al->addWidget(UI::label("Out-of-stock books and overdue loans", "CardHint"));
    attentionTable = new QTableWidget;
    UI::prepareTable(attentionTable, {"Item", "Details", "Status"});
    attentionTable->setItemDelegateForColumn(2, new PillDelegate(attentionTable));
    attentionTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Fixed);
    attentionTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    attentionTable->setColumnWidth(0, 80);
    attentionTable->setColumnWidth(2, 140);
    attentionTable->verticalHeader()->setDefaultSectionSize(38);
    attentionTable->setSelectionMode(QAbstractItemView::NoSelection);
    al->addWidget(attentionTable);
    bottom->addWidget(attentionCard, 1);

    auto *dsCard = UI::card();
    auto *dl = new QVBoxLayout(dsCard);
    dl->setContentsMargins(22, 18, 22, 18);
    dl->setSpacing(10);
    auto *dhead = new QHBoxLayout;
    auto *dt = new QVBoxLayout;
    dt->setSpacing(0);
    dt->addWidget(UI::label("Data structures in memory", "CardTitle"));
    dt->addWidget(UI::label("Every record lives in a hand-written linked list", "CardHint"));
    dhead->addLayout(dt, 1);
    auto *goDs = UI::button("Visualise", "accent");
    dhead->addWidget(goDs, 0, Qt::AlignTop);
    dl->addLayout(dhead);
    sllChip = structureChip(Theme::Teal, Theme::TealSoft);
    dllChip = structureChip(Theme::Indigo, Theme::IndigoSoft);
    cllChip = structureChip(Theme::Amber, Theme::AmberSoft);
    dl->addWidget(sllChip);
    dl->addWidget(dllChip);
    dl->addWidget(cllChip);
    dl->addStretch();
    dsCard->setMinimumWidth(430);
    bottom->addWidget(dsCard, 0);
    root->addLayout(bottom, 1);

    connect(goBorrow, &QPushButton::clicked, this, [this] { emit navigate(3); });
    connect(goDs, &QPushButton::clicked, this, [this] { emit navigate(4); });

    refresh();
}

void DashboardPage::refresh()
{
    const std::string today = QDate::currentDate().toString(Qt::ISODate).toStdString();
    const int titles = lib.books().size();
    const int copies = lib.books().totalCopies();
    const int available = lib.books().availableCopies();
    const int issued = lib.transactions().activeCount();

    int overdue = 0, returned = 0;
    lib.transactions().forEach([&](const Transaction &t) {
        if (t.status == TxStatus::Issued && t.dueDate < today) ++overdue;
        if (t.status == TxStatus::Returned) ++returned;
    });
    int activeMembers = 0;
    lib.members().forEachForward([&](const Member &m) {
        if (lib.transactions().activeForMember(m.id) > 0) ++activeMembers;
    });

    booksCard->setValue(QString::number(titles), QString("%1 copies in total").arg(copies));
    membersCard->setValue(QString::number(lib.members().size()),
                          QString("%1 currently borrowing").arg(activeMembers));
    issuedCard->setValue(QString::number(issued),
                         overdue > 0 ? QString("%1 overdue").arg(overdue) : QString("none overdue"));
    availableCard->setValue(QString::number(available),
                            copies > 0 ? QString("%1% of all copies").arg(qRound(100.0 * available / copies))
                                       : QString("no copies yet"));

    donut->setSlices({{"On the shelf", available, Theme::Teal},
                      {"Issued (on time)", issued - overdue, Theme::Gold},
                      {"Overdue", overdue, Theme::Red}},
                     QString::number(copies), "total copies");

    // recent: insert each visited node at the top, so newest appear first
    recentTable->clearSpans();
    recentTable->setRowCount(0);
    lib.transactions().forEach([&](const Transaction &t) {
        recentTable->insertRow(0);
        const Book *b = lib.books().findById(t.bookId);
        const Member *m = lib.members().findById(t.memberId);
        auto *idItem = new QTableWidgetItem(QString::fromStdString(t.id));
        QFont bold = idItem->font();
        bold.setBold(true);
        idItem->setFont(bold);
        recentTable->setItem(0, 0, idItem);
        recentTable->setItem(0, 1, new QTableWidgetItem(b ? QString::fromStdString(b->title)
                                                          : QString::fromStdString(t.bookId)));
        recentTable->setItem(0, 2, new QTableWidgetItem(m ? QString::fromStdString(m->name)
                                                          : QString::fromStdString(t.memberId)));
        recentTable->setItem(0, 3, new QTableWidgetItem(UI::prettyDate(QString::fromStdString(t.dueDate))));
        QString status = t.status == TxStatus::Returned ? "Returned"
                         : (t.dueDate < today ? "Overdue" : "Issued");
        recentTable->setItem(0, 4, new QTableWidgetItem(status));
    });
    while (recentTable->rowCount() > 5) recentTable->removeRow(5);
    if (recentTable->rowCount() == 0)
        UI::showEmptyState(recentTable, "No borrowing activity yet.");

    // needs attention
    attentionTable->clearSpans();
    attentionTable->setRowCount(0);
    auto addRow = [this](const QString &a, const QString &b, const QString &c) {
        const int r = attentionTable->rowCount();
        attentionTable->insertRow(r);
        auto *it = new QTableWidgetItem(a);
        QFont bold = it->font();
        bold.setBold(true);
        it->setFont(bold);
        attentionTable->setItem(r, 0, it);
        attentionTable->setItem(r, 1, new QTableWidgetItem(b));
        attentionTable->setItem(r, 2, new QTableWidgetItem(c));
    };
    lib.transactions().forEach([&](const Transaction &t) {
        if (t.status == TxStatus::Issued && t.dueDate < today) {
            const Member *m = lib.members().findById(t.memberId);
            const int days = QDate::fromString(QString::fromStdString(t.dueDate), Qt::ISODate)
                                 .daysTo(QDate::currentDate());
            addRow(QString::fromStdString(t.id),
                   QString("%1 has %2").arg(m ? QString::fromStdString(m->name) : QString::fromStdString(t.memberId),
                                            QString::fromStdString(t.bookId)),
                   QString("Overdue %1d").arg(days));
        }
    });
    lib.books().forEach([&](const Book &b) {
        if (b.availableQuantity == 0)
            addRow(QString::fromStdString(b.id), QString::fromStdString(b.title), "Out of stock");
    });
    if (attentionTable->rowCount() == 0)
        UI::showEmptyState(attentionTable, "All clear: nothing overdue and every title has a copy.");

    sllChip->setText(QString("<b>Singly linked list</b> &nbsp;·&nbsp; Books &nbsp;·&nbsp; %1 nodes").arg(titles));
    dllChip->setText(QString("<b>Doubly linked list</b> &nbsp;·&nbsp; Members &nbsp;·&nbsp; %1 nodes")
                         .arg(lib.members().size()));
    cllChip->setText(QString("<b>Circular linked list</b> &nbsp;·&nbsp; Transactions &nbsp;·&nbsp; %1 nodes")
                         .arg(lib.transactions().size()));
    Q_UNUSED(returned);
}
