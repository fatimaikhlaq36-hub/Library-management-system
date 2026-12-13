// ===========================================================================
//  Borrowing Management screen  ->  TransactionList (Circular Linked List)
//  Issuing / returning also updates the book's available quantity in the
//  Singly Linked List.
// ===========================================================================
#include "Pages.h"
#include "Theme.h"
#include "Widgets.h"

#include <QComboBox>
#include <QCompleter>
#include <QDate>
#include <QDateEdit>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>

static QString todayIso() { return QDate::currentDate().toString(Qt::ISODate); }

// Editable combos show "B001 - Title"; the ID is the first word.
static QString idFromCombo(const QComboBox *combo)
{
    const QString text = combo->currentText().trimmed();
    return text.section(' ', 0, 0).toUpper();
}

static QDateEdit *makeDateEdit()
{
    auto *d = new QDateEdit(QDate::currentDate());
    d->setCalendarPopup(true);
    d->setDisplayFormat("d MMM yyyy");
    return d;
}

static QWidget *field(const QString &caption, QWidget *w)
{
    auto *box = new QWidget;
    auto *l = new QVBoxLayout(box);
    l->setContentsMargins(0, 0, 0, 0);
    l->setSpacing(4);
    l->addWidget(UI::label(caption, "FieldLabel"));
    l->addWidget(w);
    return box;
}

BorrowPage::BorrowPage(Library &library, QWidget *parent) : BasePage(library, parent)
{
    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(32, 28, 32, 28);
    root->setSpacing(20);
    root->addWidget(UI::pageHeader("Borrowing Management",
                                   "Issue and return books. Transactions are stored in a Circular Linked List."));

    // ---------------- top row: issue + return cards ----------------
    auto *top = new QHBoxLayout;
    top->setSpacing(20);
    root->addLayout(top);

    auto *issueCard = UI::card();
    auto *il = new QVBoxLayout(issueCard);
    il->setContentsMargins(22, 18, 22, 20);
    il->setSpacing(10);
    il->addWidget(UI::label("Issue a book", "CardTitle"));
    il->addWidget(UI::label("Creates a transaction node and reduces the book's available copies by one.", "CardHint"));

    txIdEdit = new QLineEdit;
    txIdEdit->setMaxLength(7);
    bookCombo = new QComboBox;
    bookCombo->setEditable(true);
    bookCombo->setInsertPolicy(QComboBox::NoInsert);
    bookCombo->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    bookCombo->setMinimumContentsLength(12);
    bookCombo->completer()->setCompletionMode(QCompleter::PopupCompletion);
    bookCombo->completer()->setFilterMode(Qt::MatchContains);
    bookCombo->lineEdit()->setPlaceholderText("Type or choose a Book ID");
    memberCombo = new QComboBox;
    memberCombo->setEditable(true);
    memberCombo->setInsertPolicy(QComboBox::NoInsert);
    memberCombo->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    memberCombo->setMinimumContentsLength(10);
    memberCombo->completer()->setCompletionMode(QCompleter::PopupCompletion);
    memberCombo->completer()->setFilterMode(Qt::MatchContains);
    memberCombo->lineEdit()->setPlaceholderText("Type or choose a Member ID");
    borrowDate = makeDateEdit();
    dueDate = makeDateEdit();
    dueDate->setDate(QDate::currentDate().addDays(Library::LOAN_PERIOD_DAYS));

    auto *grid = new QGridLayout;
    grid->setHorizontalSpacing(14);
    grid->setVerticalSpacing(10);
    grid->addWidget(field("TRANSACTION ID", txIdEdit), 0, 0);
    grid->addWidget(field("BORROW DATE", borrowDate), 0, 1);
    grid->addWidget(field("DUE DATE (14-DAY LOAN)", dueDate), 0, 2);
    grid->addWidget(field("BOOK", bookCombo), 1, 0, 1, 2);
    grid->addWidget(field("MEMBER", memberCombo), 1, 2);
    grid->setColumnStretch(0, 1);
    grid->setColumnStretch(1, 1);
    grid->setColumnStretch(2, 1);
    il->addLayout(grid);
    auto *issueBtn = UI::button("Issue Book", "primary");
    auto *issueRow = new QHBoxLayout;
    issueRow->addStretch();
    issueRow->addWidget(issueBtn);
    il->addLayout(issueRow);
    top->addWidget(issueCard, 3);

    auto *returnCard = UI::card();
    auto *rl = new QVBoxLayout(returnCard);
    rl->setContentsMargins(22, 18, 22, 20);
    rl->setSpacing(10);
    rl->addWidget(UI::label("Return a book", "CardTitle"));
    rl->addWidget(UI::label("Marks the transaction Returned and restores one copy.", "CardHint"));
    returnIdEdit = new QLineEdit;
    returnIdEdit->setPlaceholderText("e.g. T003 or select a row");
    returnIdEdit->setMaxLength(7);
    returnDate = makeDateEdit();
    auto *rgrid = new QHBoxLayout;
    rgrid->setSpacing(14);
    rgrid->addWidget(field("TRANSACTION ID", returnIdEdit), 1);
    rgrid->addWidget(field("RETURN DATE", returnDate), 1);
    rl->addLayout(rgrid);
    returnInfo = UI::label("Select an issued transaction below.", "InfoBox");
    returnInfo->setWordWrap(true);
    returnInfo->setMinimumHeight(54);
    rl->addWidget(returnInfo);
    auto *retRow = new QHBoxLayout;
    auto *removeBtn = UI::button("Remove record", "danger");
    removeBtn->setToolTip("Delete a completed (returned) transaction node from the circular list");
    auto *returnBtn = UI::button("Return Book", "accent");
    retRow->addWidget(removeBtn);
    retRow->addStretch();
    retRow->addWidget(returnBtn);
    rl->addLayout(retRow);
    top->addWidget(returnCard, 2);

    // ---------------- transactions table ----------------
    auto *tableCard = UI::card();
    auto *tl = new QVBoxLayout(tableCard);
    tl->setContentsMargins(22, 18, 22, 14);
    tl->setSpacing(12);
    auto *head = new QHBoxLayout;
    auto *titles = new QVBoxLayout;
    titles->setSpacing(0);
    titles->addWidget(UI::label("Transactions", "CardTitle"));
    auto *hint = UI::label("Circular traversal: start at head, stop on reaching head again.", "CardHint");
    hint->setWordWrap(true);
    titles->addWidget(hint);
    head->addLayout(titles, 1);
    const char *names[4] = {"All", "Active", "Overdue", "Returned"};
    for (int i = 0; i < 4; ++i) {
        filterBtns[i] = UI::button(names[i], "segment");
        filterBtns[i]->setCheckable(true);
        head->addWidget(filterBtns[i]);
        connect(filterBtns[i], &QPushButton::clicked, this, [this, i] {
            statusFilter = i;
            for (int j = 0; j < 4; ++j) filterBtns[j]->setChecked(j == i);
            refresh();
        });
    }
    filterBtns[0]->setChecked(true);
    filterEdit = new QLineEdit;
    filterEdit->setPlaceholderText("Filter by ID, title or name...");
    filterEdit->setFixedWidth(200);
    filterEdit->addAction(UI::icon(UI::IconType::Search, Theme::Muted, 16), QLineEdit::LeadingPosition);
    head->addSpacing(8);
    head->addWidget(filterEdit);
    tl->addLayout(head);

    table = new QTableWidget;
    UI::prepareTable(table, {"Txn ID", "Book", "Title", "Member", "Name", "Borrowed", "Due", "Returned", "Status"});
    table->setItemDelegateForColumn(8, new PillDelegate(table));
    auto *hh = table->horizontalHeader();
    hh->setSectionResizeMode(QHeaderView::Fixed);
    hh->setSectionResizeMode(2, QHeaderView::Stretch);
    table->setColumnWidth(0, 70);
    table->setColumnWidth(1, 64);
    table->setColumnWidth(3, 76);
    table->setColumnWidth(4, 140);
    table->setColumnWidth(5, 112);
    table->setColumnWidth(6, 112);
    table->setColumnWidth(7, 112);
    table->setColumnWidth(8, 128);
    table->setMinimumHeight(260);
    tl->addWidget(table, 1);
    footer = UI::label("", "ListFooter");
    tl->addWidget(footer);
    root->addWidget(tableCard, 1);

    // ---------------- signals & slots ----------------
    connect(issueBtn, &QPushButton::clicked, this, &BorrowPage::onIssue);
    connect(returnBtn, &QPushButton::clicked, this, &BorrowPage::onReturn);
    connect(removeBtn, &QPushButton::clicked, this, &BorrowPage::onDeleteRecord);
    connect(table, &QTableWidget::itemSelectionChanged, this, &BorrowPage::onRowSelected);
    connect(returnIdEdit, &QLineEdit::textChanged, this, &BorrowPage::updateReturnInfo);
    connect(returnDate, &QDateEdit::dateChanged, this, &BorrowPage::updateReturnInfo);
    connect(filterEdit, &QLineEdit::textChanged, this, &BorrowPage::refresh);
    connect(borrowDate, &QDateEdit::dateChanged, this, [this](const QDate &d) {
        dueDate->setDate(d.addDays(Library::LOAN_PERIOD_DAYS));
    });

    refresh();
}

void BorrowPage::fillCombos()
{
    const QString keepBook = bookCombo->currentText();
    const QString keepMember = memberCombo->currentText();
    bookCombo->clear();
    memberCombo->clear();
    lib.books().forEach([this](const Book &b) {
        QString text = QString("%1 - %2").arg(QString::fromStdString(b.id), QString::fromStdString(b.title));
        text += b.availableQuantity > 0 ? QString("  (%1 available)").arg(b.availableQuantity)
                                        : QStringLiteral("  (out of stock)");
        bookCombo->addItem(text);
    });
    lib.members().forEachForward([this](const Member &m) {
        memberCombo->addItem(QString("%1 - %2").arg(QString::fromStdString(m.id), QString::fromStdString(m.name)));
    });
    bookCombo->setCurrentIndex(-1);
    memberCombo->setCurrentIndex(-1);
    bookCombo->setEditText(keepBook);
    memberCombo->setEditText(keepMember);
}

void BorrowPage::refresh()
{
    fillCombos();
    if (txIdEdit->text().isEmpty() || lib.transactions().findById(txIdEdit->text().toUpper().toStdString()))
        txIdEdit->setText(QString::fromStdString(lib.nextId('T')));

    table->clearSpans();
    table->setRowCount(0);
    const std::string today = todayIso().toStdString();
    const QString needle = filterEdit->text().trimmed().toLower();
    int shown = 0, active = 0, overdueCount = 0;

    // Circular traversal (see TransactionList::forEach)
    lib.transactions().forEach([&](const Transaction &t) {
        const bool issued = t.status == TxStatus::Issued;
        const bool overdue = issued && t.dueDate < today;
        if (issued) ++active;
        if (overdue) ++overdueCount;
        if (statusFilter == 1 && !issued) return;
        if (statusFilter == 2 && !overdue) return;
        if (statusFilter == 3 && issued) return;

        const Book *b = lib.books().findById(t.bookId);
        const Member *m = lib.members().findById(t.memberId);
        const QString title = b ? QString::fromStdString(b->title) : QStringLiteral("(deleted book)");
        const QString name = m ? QString::fromStdString(m->name) : QStringLiteral("(removed member)");
        if (!needle.isEmpty()) {
            const QString hay = QString::fromStdString(t.id + " " + t.bookId + " " + t.memberId).toLower() +
                                " " + title.toLower() + " " + name.toLower();
            if (!hay.contains(needle)) return;
        }

        const int r = table->rowCount();
        table->insertRow(r);
        auto *idItem = new QTableWidgetItem(QString::fromStdString(t.id));
        QFont bold = idItem->font();
        bold.setBold(true);
        idItem->setFont(bold);
        idItem->setForeground(Theme::Amber.darker(115));
        table->setItem(r, 0, idItem);
        table->setItem(r, 1, new QTableWidgetItem(QString::fromStdString(t.bookId)));
        table->setItem(r, 2, new QTableWidgetItem(title));
        table->setItem(r, 3, new QTableWidgetItem(QString::fromStdString(t.memberId)));
        table->setItem(r, 4, new QTableWidgetItem(name));
        table->setItem(r, 5, new QTableWidgetItem(UI::prettyDate(QString::fromStdString(t.borrowDate))));
        auto *due = new QTableWidgetItem(UI::prettyDate(QString::fromStdString(t.dueDate)));
        if (overdue) due->setForeground(Theme::Red);
        table->setItem(r, 6, due);
        table->setItem(r, 7, new QTableWidgetItem(UI::prettyDate(QString::fromStdString(t.returnDate))));

        QString status = "Returned";
        if (overdue) {
            const int days = QDate::fromString(QString::fromStdString(t.dueDate), Qt::ISODate)
                                 .daysTo(QDate::currentDate());
            status = QString("Overdue %1d").arg(days);
        } else if (issued) {
            status = "Issued";
        } else if (t.returnDate > t.dueDate) {
            status = "Late";
        }
        table->setItem(r, 8, new QTableWidgetItem(status));
        ++shown;
    });

    const int total = lib.transactions().size();
    if (total == 0)
        UI::showEmptyState(table, "No transactions yet (tail = nullptr). Issue a book to create the first node.");
    else if (shown == 0)
        UI::showEmptyState(table, "No transactions match the current filter.");

    footer->setText(QString("<b>Circular linked list</b> &nbsp;·&nbsp; %1 node(s) &nbsp;·&nbsp; "
                            "%2 active, %3 overdue &nbsp;·&nbsp; showing %4 &nbsp;·&nbsp; tail-&gt;next = head")
                        .arg(total).arg(active).arg(overdueCount).arg(shown));
    updateReturnInfo();
}

void BorrowPage::onRowSelected()
{
    const auto rows = table->selectionModel()->selectedRows();
    if (rows.isEmpty()) return;
    if (auto *item = table->item(rows.first().row(), 0))
        if (table->columnSpan(rows.first().row(), 0) == 1)
            returnIdEdit->setText(item->text());
}

void BorrowPage::updateReturnInfo()
{
    const QString id = returnIdEdit->text().trimmed().toUpper();
    if (id.isEmpty()) {
        returnInfo->setText("Select an issued transaction below, or type its ID.");
        return;
    }
    const Transaction *t = lib.transactions().findById(id.toStdString());
    if (!t) {
        returnInfo->setText(QString("<span style='color:#DC2626'>No transaction with ID <b>%1</b>.</span>").arg(id));
        return;
    }
    const Book *b = lib.books().findById(t->bookId);
    const Member *m = lib.members().findById(t->memberId);
    QString text = QString("<b>%1</b> &nbsp;%2 &rarr; %3<br>")
                       .arg(id, b ? QString::fromStdString(b->title).toHtmlEscaped() : QString::fromStdString(t->bookId),
                            m ? QString::fromStdString(m->name).toHtmlEscaped() : QString::fromStdString(t->memberId));
    if (t->status == TxStatus::Returned) {
        text += QString("<span style='color:#16A34A'>Already returned on %1.</span>")
                    .arg(UI::prettyDate(QString::fromStdString(t->returnDate)));
    } else {
        const QDate due = QDate::fromString(QString::fromStdString(t->dueDate), Qt::ISODate);
        const int late = due.daysTo(returnDate->date());
        if (late > 0)
            text += QString("Due %1 &nbsp;·&nbsp; <span style='color:#DC2626'><b>%2 day(s) late</b></span>")
                        .arg(UI::prettyDate(QString::fromStdString(t->dueDate))).arg(late);
        else
            text += QString("Due %1 &nbsp;·&nbsp; <span style='color:#16A34A'>on time</span>")
                        .arg(UI::prettyDate(QString::fromStdString(t->dueDate)));
    }
    returnInfo->setText(text);
}

void BorrowPage::onIssue()
{
    const OpResult r = lib.issueBook(txIdEdit->text().toStdString(), idFromCombo(bookCombo).toStdString(),
                                     idFromCombo(memberCombo).toStdString(),
                                     borrowDate->date().toString(Qt::ISODate).toStdString(),
                                     dueDate->date().toString(Qt::ISODate).toStdString());
    if (r.ok) {
        txIdEdit->clear();          // refresh() will suggest the next free ID
        bookCombo->setEditText("");
        memberCombo->setEditText("");
    }
    report(r);
}

void BorrowPage::onReturn()
{
    QString id = returnIdEdit->text();
    if (report(lib.returnBook(id.toStdString(), returnDate->date().toString(Qt::ISODate).toStdString())))
        returnIdEdit->clear();
}

void BorrowPage::onDeleteRecord()
{
    const QString id = returnIdEdit->text().trimmed().toUpper();
    const Transaction *t = lib.transactions().findById(id.toStdString());
    if (t && t->status == TxStatus::Returned &&
        QMessageBox::question(this, "Remove transaction",
                              QString("Remove completed transaction %1 from the circular list?").arg(id)) !=
            QMessageBox::Yes)
        return;
    if (report(lib.deleteTransaction(id.toStdString())))
        returnIdEdit->clear();
}
