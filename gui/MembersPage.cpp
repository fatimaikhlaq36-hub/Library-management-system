// ===========================================================================
//  Member Management screen  ->  MemberList (Doubly Linked List)
// ===========================================================================
#include "Pages.h"
#include "Theme.h"
#include "Widgets.h"

#include <QComboBox>
#include <QDate>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>

static void addField(QVBoxLayout *lay, const QString &caption, QWidget *field)
{
    lay->addWidget(UI::label(caption, "FieldLabel"));
    lay->addWidget(field);
    lay->addSpacing(6);
}

MembersPage::MembersPage(Library &library, QWidget *parent) : BasePage(library, parent)
{
    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(32, 28, 32, 28);
    root->setSpacing(20);
    root->addWidget(UI::pageHeader("Member Management",
                                   "Register and maintain library members. Stored in a Doubly Linked List."));

    auto *body = new QHBoxLayout;
    body->setSpacing(20);
    root->addLayout(body, 1);

    // ---------------- form card ----------------
    auto *form = UI::card();
    form->setFixedWidth(310);
    auto *fl = new QVBoxLayout(form);
    fl->setContentsMargins(22, 20, 22, 20);
    fl->setSpacing(4);
    fl->addWidget(UI::label("Member details", "CardTitle"));
    fl->addWidget(UI::label("Select a row to load it into the form.", "CardHint"));
    fl->addSpacing(12);

    idEdit = new QLineEdit;
    idEdit->setPlaceholderText("e.g. M010");
    idEdit->setMaxLength(7);
    nameEdit = new QLineEdit;
    nameEdit->setPlaceholderText("Full name");
    contactEdit = new QLineEdit;
    contactEdit->setPlaceholderText("0300-1234567 or name@mail.com");

    addField(fl, "MEMBER ID", idEdit);
    addField(fl, "FULL NAME", nameEdit);
    addField(fl, "CONTACT (PHONE OR E-MAIL)", contactEdit);
    fl->addSpacing(8);

    auto *addBtn = UI::button("Register Member", "primary");
    auto *updBtn = UI::button("Update", "secondary");
    auto *delBtn = UI::button("Remove", "danger");
    auto *clrBtn = UI::button("Clear", "secondary");
    fl->addWidget(addBtn);
    auto *row = new QHBoxLayout;
    row->addWidget(updBtn);
    row->addWidget(delBtn);
    fl->addLayout(row);
    fl->addWidget(clrBtn);
    fl->addSpacing(14);

    auto *info = UI::label(
        "<b>How it is stored</b><br>Each node has <i>prev</i> and <i>next</i>. Removing a member "
        "reconnects both neighbours: <span style='font-family:monospace'>prev-&gt;next = next</span> and "
        "<span style='font-family:monospace'>next-&gt;prev = prev</span>. Members with books on loan "
        "cannot be removed.",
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
    titles->addWidget(UI::label("Registered members", "CardTitle"));
    titles->addWidget(UI::label("A doubly linked list can be displayed in both directions.", "CardHint"));
    titleRow->addLayout(titles, 1);
    forwardBtn = UI::button(QString::fromUtf8("Forward  head → tail"), "segment");
    backwardBtn = UI::button(QString::fromUtf8("Backward  tail → head"), "segment");
    forwardBtn->setCheckable(true);
    backwardBtn->setCheckable(true);
    forwardBtn->setChecked(true);
    titleRow->addWidget(forwardBtn);
    titleRow->addWidget(backwardBtn);
    tl->addLayout(titleRow);

    auto *searchRow = new QHBoxLayout;
    searchRow->setSpacing(8);
    searchField = new QComboBox;
    searchField->addItems({"All fields", "Member ID", "Name"});
    searchField->setFixedWidth(130);
    searchEdit = new QLineEdit;
    searchEdit->setPlaceholderText("Search members by ID or name...");
    searchEdit->addAction(UI::icon(UI::IconType::Search, Theme::Muted, 16), QLineEdit::LeadingPosition);
    auto *searchBtn = UI::button("Search", "primary");
    auto *allBtn = UI::button("Show All", "secondary");
    searchRow->addWidget(searchField);
    searchRow->addWidget(searchEdit, 1);
    searchRow->addWidget(searchBtn);
    searchRow->addWidget(allBtn);
    tl->addLayout(searchRow);

    table = new QTableWidget;
    UI::prepareTable(table, {"#", "Member ID", "Name", "Contact", "Loans"});
    table->setItemDelegateForColumn(4, new PillDelegate(table));
    auto *hh = table->horizontalHeader();
    hh->setSectionResizeMode(QHeaderView::Fixed);
    hh->setSectionResizeMode(2, QHeaderView::Stretch);
    table->setColumnWidth(0, 50);
    table->setColumnWidth(1, 110);
    table->setColumnWidth(3, 230);
    table->setColumnWidth(4, 150);
    tl->addWidget(table, 1);

    footer = UI::label("", "ListFooter");
    tl->addWidget(footer);
    body->addWidget(tableCard, 1);

    // ---------------- signals & slots ----------------
    connect(addBtn, &QPushButton::clicked, this, &MembersPage::onAdd);
    connect(updBtn, &QPushButton::clicked, this, &MembersPage::onUpdate);
    connect(delBtn, &QPushButton::clicked, this, &MembersPage::onDelete);
    connect(clrBtn, &QPushButton::clicked, this, &MembersPage::onClearForm);
    connect(searchBtn, &QPushButton::clicked, this, &MembersPage::onSearch);
    connect(searchEdit, &QLineEdit::returnPressed, this, &MembersPage::onSearch);
    connect(allBtn, &QPushButton::clicked, this, &MembersPage::onShowAll);
    connect(table, &QTableWidget::itemSelectionChanged, this, &MembersPage::onRowSelected);
    connect(forwardBtn, &QPushButton::clicked, this, [this] {
        backward = false;
        forwardBtn->setChecked(true);
        backwardBtn->setChecked(false);
        refresh();
    });
    connect(backwardBtn, &QPushButton::clicked, this, [this] {
        backward = true;
        backwardBtn->setChecked(true);
        forwardBtn->setChecked(false);
        refresh();
    });

    refresh();
    onClearForm();   // pre-fill the next free Member ID
}

void MembersPage::refresh()
{
    // While the form is not being used, keep suggesting the next free ID
    if (nameEdit->text().isEmpty() && contactEdit->text().isEmpty())
        idEdit->setText(QString::fromStdString(lib.nextId('M')));

    table->clearSpans();
    table->setRowCount(0);
    const QString needle = filterText.toLower();
    const std::string today = QDate::currentDate().toString(Qt::ISODate).toStdString();
    int shown = 0, position = 0;

    auto visit = [&](const Member &m) {
        ++position;
        const QString id = QString::fromStdString(m.id);
        const QString name = QString::fromStdString(m.name);
        if (!needle.isEmpty()) {
            bool match = false;
            if (filterField == 0) match = id.toLower().contains(needle) || name.toLower().contains(needle);
            if (filterField == 1) match = id.toLower() == needle;
            if (filterField == 2) match = name.toLower().contains(needle);
            if (!match) return;
        }
        int loans = 0, overdue = 0;
        lib.transactions().forEach([&](const Transaction &t) {
            if (t.memberId == m.id && t.status == TxStatus::Issued) {
                ++loans;
                if (t.dueDate < today) ++overdue;
            }
        });

        const int r = table->rowCount();
        table->insertRow(r);
        auto *pos = new QTableWidgetItem(QString::number(position));
        pos->setForeground(Theme::Muted);
        table->setItem(r, 0, pos);
        auto *idItem = new QTableWidgetItem(id);
        QFont bold = idItem->font();
        bold.setBold(true);
        idItem->setFont(bold);
        idItem->setForeground(Theme::Indigo);
        table->setItem(r, 1, idItem);
        table->setItem(r, 2, new QTableWidgetItem(name));
        table->setItem(r, 3, new QTableWidgetItem(QString::fromStdString(m.contact)));
        QString status = "Clear";
        if (overdue > 0) status = QString("Overdue (%1)").arg(overdue);
        else if (loans > 0) status = QString("On loan (%1)").arg(loans);
        table->setItem(r, 4, new QTableWidgetItem(status));
        ++shown;
    };

    // Forward uses next pointers, backward uses prev pointers
    if (backward) lib.members().forEachBackward(visit);
    else lib.members().forEachForward(visit);

    const int total = lib.members().size();
    if (total == 0)
        UI::showEmptyState(table, "No members registered yet (head = tail = nullptr).");
    else if (shown == 0)
        UI::showEmptyState(table, QString("No member matches \"%1\".").arg(filterText));

    QString text = QString("<b>Doubly linked list</b> &nbsp;·&nbsp; %1 node(s) &nbsp;·&nbsp; traversal: %2")
                       .arg(total)
                       .arg(backward ? "tail → head using <i>prev</i> pointers"
                                     : "head → tail using <i>next</i> pointers");
    if (!filterText.isEmpty())
        text += QString(" &nbsp;·&nbsp; <span style='color:#4F46E5'><b>showing %1 of %2</b></span>").arg(shown).arg(total);
    footer->setText(text);
}

QString MembersPage::selectedId() const
{
    const auto rows = table->selectionModel()->selectedRows();
    if (rows.isEmpty()) return {};
    auto *item = table->item(rows.first().row(), 1);
    return item ? item->text() : QString();
}

void MembersPage::onRowSelected()
{
    const QString id = selectedId();
    if (id.isEmpty()) return;
    if (const Member *m = lib.members().findById(id.toStdString())) {
        idEdit->setText(QString::fromStdString(m->id));
        nameEdit->setText(QString::fromStdString(m->name));
        contactEdit->setText(QString::fromStdString(m->contact));
    }
}

void MembersPage::onAdd()
{
    if (report(lib.addMember(idEdit->text().toStdString(), nameEdit->text().toStdString(),
                             contactEdit->text().toStdString())))
        onClearForm();
}

void MembersPage::onUpdate()
{
    report(lib.updateMember(idEdit->text().toStdString(), nameEdit->text().toStdString(),
                            contactEdit->text().toStdString()));
}

void MembersPage::onDelete()
{
    QString id = idEdit->text().trimmed().toUpper();
    if (id.isEmpty()) id = selectedId();
    if (id.isEmpty()) {
        emit notify(false, "Enter a Member ID or select a member in the table first.");
        return;
    }
    const Member *m = lib.members().findById(id.toStdString());
    if (m && lib.transactions().activeForMember(m->id) == 0 &&
        QMessageBox::question(this, "Remove member",
                              QString("Remove %1 (%2) from the member list?")
                                  .arg(QString::fromStdString(m->name), id)) != QMessageBox::Yes)
        return;
    if (report(lib.deleteMember(id.toStdString())))
        onClearForm();
}

void MembersPage::onClearForm()
{
    idEdit->setText(QString::fromStdString(lib.nextId('M')));
    nameEdit->clear();
    contactEdit->clear();
    table->clearSelection();
    nameEdit->setFocus();
}

void MembersPage::onSearch()
{
    const QString text = searchEdit->text().trimmed();
    if (text.isEmpty()) {
        emit notify(false, "Type a member ID or name to search for.");
        return;
    }
    filterText = text;
    filterField = searchField->currentIndex();
    refresh();
    if (table->rowCount() == 1 && table->columnSpan(0, 0) > 1)
        emit notify(false, QString("Record not found: no member matches \"%1\".").arg(text));
}

void MembersPage::onShowAll()
{
    filterText.clear();
    searchEdit->clear();
    refresh();
}
