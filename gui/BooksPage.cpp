// ===========================================================================
//  Book Management screen  ->  BookList (Singly Linked List)
// ===========================================================================
#include "Pages.h"
#include "Theme.h"
#include "Widgets.h"

#include <QComboBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSpinBox>
#include <QTableWidget>
#include <QVBoxLayout>

static void addField(QVBoxLayout *lay, const QString &caption, QWidget *field)
{
    lay->addWidget(UI::label(caption, "FieldLabel"));
    lay->addWidget(field);
    lay->addSpacing(6);
}

BooksPage::BooksPage(Library &library, QWidget *parent) : BasePage(library, parent)
{
    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(32, 28, 32, 28);
    root->setSpacing(20);
    root->addWidget(UI::pageHeader("Book Management",
                                   "Add, search, update and remove books. Stored in a Singly Linked List."));

    auto *body = new QHBoxLayout;
    body->setSpacing(20);
    root->addLayout(body, 1);

    // ---------------- form card ----------------
    auto *form = UI::card();
    form->setFixedWidth(310);
    auto *fl = new QVBoxLayout(form);
    fl->setContentsMargins(22, 20, 22, 20);
    fl->setSpacing(4);
    fl->addWidget(UI::label("Book details", "CardTitle"));
    fl->addWidget(UI::label("Select a row to load it into the form.", "CardHint"));
    fl->addSpacing(12);

    idEdit = new QLineEdit;
    idEdit->setPlaceholderText("e.g. B015");
    idEdit->setMaxLength(7);
    titleEdit = new QLineEdit;
    titleEdit->setPlaceholderText("Book title");
    authorEdit = new QLineEdit;
    authorEdit->setPlaceholderText("Author name");
    qtyEdit = new QSpinBox;
    qtyEdit->setRange(1, 999);
    qtyEdit->setValue(1);

    addField(fl, "BOOK ID", idEdit);
    addField(fl, "TITLE", titleEdit);
    addField(fl, "AUTHOR", authorEdit);
    addField(fl, "TOTAL QUANTITY", qtyEdit);
    fl->addSpacing(8);

    auto *addBtn = UI::button("Add Book", "primary");
    auto *updBtn = UI::button("Update", "secondary");
    auto *delBtn = UI::button("Delete", "danger");
    auto *clrBtn = UI::button("Clear", "secondary");
    fl->addWidget(addBtn);
    auto *row = new QHBoxLayout;
    row->addWidget(updBtn);
    row->addWidget(delBtn);
    fl->addLayout(row);
    fl->addWidget(clrBtn);
    fl->addSpacing(14);

    auto *info = UI::label(
        "<b>How it is stored</b><br>Add creates a new node and links it after the "
        "<i>tail</i>. Delete walks from <i>head</i>, keeps the previous node and sets "
        "<span style='font-family:monospace'>prev-&gt;next = cur-&gt;next</span>.",
        "InfoBox");
    info->setWordWrap(true);
    fl->addWidget(info);
    fl->addStretch();
    body->addWidget(form);

    // ---------------- table card ----------------
    auto *tableCard = UI::card();
    auto *tl = new QVBoxLayout(tableCard);
    tl->setContentsMargins(22, 20, 22, 16);
    tl->setSpacing(12);

    auto *titleRow = new QHBoxLayout;
    auto *titles = new QVBoxLayout;
    titles->setSpacing(0);
    titles->addWidget(UI::label("Book records", "CardTitle"));
    titles->addWidget(UI::label("Each row is one node, displayed by traversing from head to tail.", "CardHint"));
    titleRow->addLayout(titles, 1);
    tl->addLayout(titleRow);

    auto *searchRow = new QHBoxLayout;
    searchRow->setSpacing(8);
    searchField = new QComboBox;
    searchField->addItems({"All fields", "Book ID", "Title", "Author"});
    searchField->setFixedWidth(130);
    searchEdit = new QLineEdit;
    searchEdit->setPlaceholderText("Search books...");
    searchEdit->addAction(UI::icon(UI::IconType::Search, Theme::Muted, 16), QLineEdit::LeadingPosition);
    auto *searchBtn = UI::button("Search", "primary");
    auto *allBtn = UI::button("Show All", "secondary");
    searchRow->addWidget(searchField);
    searchRow->addWidget(searchEdit, 1);
    searchRow->addWidget(searchBtn);
    searchRow->addWidget(allBtn);
    tl->addLayout(searchRow);

    table = new QTableWidget;
    UI::prepareTable(table, {"Book ID", "Title", "Author", "Total", "Availability", "Status"});
    table->setItemDelegateForColumn(4, new AvailabilityDelegate(table));
    table->setItemDelegateForColumn(5, new PillDelegate(table));
    auto *hh = table->horizontalHeader();
    hh->setSectionResizeMode(QHeaderView::Fixed);
    hh->setSectionResizeMode(1, QHeaderView::Stretch);
    table->setColumnWidth(0, 72);
    table->setColumnWidth(2, 170);
    table->setColumnWidth(3, 56);
    table->setColumnWidth(4, 130);
    table->setColumnWidth(5, 128);
    tl->addWidget(table, 1);

    footer = UI::label("", "ListFooter");
    tl->addWidget(footer);
    body->addWidget(tableCard, 1);

    // ---------------- signals & slots ----------------
    connect(addBtn, &QPushButton::clicked, this, &BooksPage::onAdd);
    connect(updBtn, &QPushButton::clicked, this, &BooksPage::onUpdate);
    connect(delBtn, &QPushButton::clicked, this, &BooksPage::onDelete);
    connect(clrBtn, &QPushButton::clicked, this, &BooksPage::onClearForm);
    connect(searchBtn, &QPushButton::clicked, this, &BooksPage::onSearch);
    connect(searchEdit, &QLineEdit::returnPressed, this, &BooksPage::onSearch);
    connect(allBtn, &QPushButton::clicked, this, &BooksPage::onShowAll);
    connect(table, &QTableWidget::itemSelectionChanged, this, &BooksPage::onRowSelected);

    refresh();
    onClearForm();   // pre-fill the next free Book ID
}

void BooksPage::refresh()
{
    // While the form is not being used, keep suggesting the next free ID
    if (titleEdit->text().isEmpty() && authorEdit->text().isEmpty())
        idEdit->setText(QString::fromStdString(lib.nextId('B')));

    table->clearSpans();
    table->setRowCount(0);
    const QString needle = filterText.toLower();
    int shown = 0;

    // Traverse the singly linked list from head to tail
    lib.books().forEach([&](const Book &b) {
        const QString id = QString::fromStdString(b.id);
        const QString title = QString::fromStdString(b.title);
        const QString author = QString::fromStdString(b.author);
        if (!needle.isEmpty()) {
            bool match = false;
            if (filterField == 0) match = id.toLower().contains(needle) || title.toLower().contains(needle) ||
                                          author.toLower().contains(needle);
            if (filterField == 1) match = id.toLower() == needle;
            if (filterField == 2) match = title.toLower().contains(needle);
            if (filterField == 3) match = author.toLower().contains(needle);
            if (!match) return;
        }
        const int r = table->rowCount();
        table->insertRow(r);
        auto *idItem = new QTableWidgetItem(id);
        QFont bold = idItem->font();
        bold.setBold(true);
        idItem->setFont(bold);
        idItem->setForeground(Theme::Teal);
        table->setItem(r, 0, idItem);
        table->setItem(r, 1, new QTableWidgetItem(title));
        table->setItem(r, 2, new QTableWidgetItem(author));
        table->setItem(r, 3, new QTableWidgetItem(QString::number(b.totalQuantity)));
        auto *avail = new QTableWidgetItem;
        avail->setData(Qt::UserRole, b.availableQuantity);
        avail->setData(Qt::UserRole + 1, b.totalQuantity);
        table->setItem(r, 4, avail);
        QString status = "Available";
        if (b.availableQuantity == 0) status = "Out of stock";
        else if (b.availableQuantity == 1 && b.totalQuantity > 1) status = "Low stock";
        table->setItem(r, 5, new QTableWidgetItem(status));
        ++shown;
    });

    const int total = lib.books().size();
    if (total == 0)
        UI::showEmptyState(table, "The book list is empty (head = nullptr). Add a book to create the first node.");
    else if (shown == 0)
        UI::showEmptyState(table, QString("No book matches \"%1\".").arg(filterText));

    QString text = QString("<b>Singly linked list</b> &nbsp;·&nbsp; %1 node(s) &nbsp;·&nbsp; %2 copies, "
                           "%3 on the shelf &nbsp;·&nbsp; traversal: head → tail")
                       .arg(total).arg(lib.books().totalCopies()).arg(lib.books().availableCopies());
    if (!filterText.isEmpty())
        text += QString(" &nbsp;·&nbsp; <span style='color:#0F766E'><b>showing %1 of %2 for \"%3\"</b></span>")
                    .arg(shown).arg(total).arg(filterText.toHtmlEscaped());
    footer->setText(text);
}

QString BooksPage::selectedId() const
{
    const auto rows = table->selectionModel()->selectedRows();
    if (rows.isEmpty()) return {};
    auto *item = table->item(rows.first().row(), 0);
    return (item && table->columnSpan(rows.first().row(), 0) == 1) ? item->text() : QString();
}

void BooksPage::onRowSelected()
{
    const QString id = selectedId();
    if (id.isEmpty()) return;
    if (const Book *b = lib.books().findById(id.toStdString())) {
        idEdit->setText(QString::fromStdString(b->id));
        titleEdit->setText(QString::fromStdString(b->title));
        authorEdit->setText(QString::fromStdString(b->author));
        qtyEdit->setValue(b->totalQuantity);
    }
}

void BooksPage::onAdd()
{
    if (report(lib.addBook(idEdit->text().toStdString(), titleEdit->text().toStdString(),
                           authorEdit->text().toStdString(), qtyEdit->value())))
        onClearForm();
}

void BooksPage::onUpdate()
{
    report(lib.updateBook(idEdit->text().toStdString(), titleEdit->text().toStdString(),
                          authorEdit->text().toStdString(), qtyEdit->value()));
}

void BooksPage::onDelete()
{
    QString id = idEdit->text().trimmed().toUpper();
    if (id.isEmpty()) id = selectedId();
    if (id.isEmpty()) {
        emit notify(false, "Enter a Book ID or select a book in the table first.");
        return;
    }
    const Book *b = lib.books().findById(id.toStdString());
    if (b && QMessageBox::question(this, "Delete book",
                                   QString("Delete \"%1\" (%2)?\nThe node will be unlinked from the list.")
                                       .arg(QString::fromStdString(b->title), id)) != QMessageBox::Yes)
        return;
    if (report(lib.deleteBook(id.toStdString())))
        onClearForm();
}

void BooksPage::onClearForm()
{
    idEdit->setText(QString::fromStdString(lib.nextId('B')));
    titleEdit->clear();
    authorEdit->clear();
    qtyEdit->setValue(1);
    table->clearSelection();
    titleEdit->setFocus();
}

void BooksPage::onSearch()
{
    const QString text = searchEdit->text().trimmed();
    if (text.isEmpty()) {
        emit notify(false, "Type something to search for.");
        return;
    }
    filterText = text;
    filterField = searchField->currentIndex();
    refresh();
    if (table->rowCount() == 1 && table->columnSpan(0, 0) > 1)
        emit notify(false, QString("Record not found: no book matches \"%1\".").arg(text));
}

void BooksPage::onShowAll()
{
    filterText.clear();
    searchEdit->clear();
    refresh();
}
