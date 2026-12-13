// ===========================================================================
//  Data Structures page: live diagrams of the three linked lists, plus a
//  "trace search" that shows how a linear search walks the nodes.
// ===========================================================================
#include "Pages.h"
#include "ListDiagram.h"
#include "Theme.h"
#include "Widgets.h"

#include <QComboBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QScrollArea>
#include <QVBoxLayout>

static QWidget *structureCard(const QString &title, const QString &usage, const QString &explanation,
                              const QString &complexity, const QColor &accent, const QColor &soft,
                              ListDiagram *diagram, QLabel *&countLabel)
{
    auto *card = UI::card();
    auto *l = new QVBoxLayout(card);
    l->setContentsMargins(22, 18, 22, 16);
    l->setSpacing(8);

    auto *head = new QHBoxLayout;
    auto *chip = new QLabel(title);
    chip->setStyleSheet(QString("background:%1; color:#FFFFFF; border-radius:11px; padding:4px 12px;"
                                " font-weight:700;").arg(accent.name()));
    head->addWidget(chip);
    auto *use = UI::label(usage, "CardTitle");
    head->addWidget(use);
    head->addStretch();
    countLabel = new QLabel;
    countLabel->setStyleSheet(QString("background:%1; color:%2; border-radius:11px; padding:4px 12px;"
                                      " font-weight:700;").arg(soft.name(), accent.darker(125).name()));
    head->addWidget(countLabel);
    l->addLayout(head);

    auto *exp = UI::label(explanation, "CardHint");
    exp->setWordWrap(true);
    l->addWidget(exp);

    auto *scroll = new QScrollArea;
    scroll->setWidget(diagram);
    scroll->setWidgetResizable(false);
    scroll->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scroll->setStyleSheet("QScrollArea { background:#FBFCFE; border:1px solid #EEF2F7; border-radius:10px; }"
                          "QScrollArea > QWidget > QWidget { background:#FBFCFE; }");
    scroll->setFixedHeight(diagram->minimumHeight() + 16);
    l->addWidget(scroll);

    auto *cx = UI::label(complexity, "ListFooter");
    l->addWidget(cx);
    return card;
}

StructuresPage::StructuresPage(Library &library, QWidget *parent) : BasePage(library, parent)
{
    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(32, 28, 32, 28);
    root->setSpacing(18);
    root->addWidget(UI::pageHeader("Data Structures",
                                   "Live diagrams drawn by following the real node pointers in memory."));

    // ---------------- trace search bar ----------------
    auto *traceCard = UI::card();
    auto *tl = new QHBoxLayout(traceCard);
    tl->setContentsMargins(20, 14, 20, 14);
    tl->setSpacing(10);
    tl->addWidget(UI::label("Trace a linear search", "CardTitle"));
    traceList = new QComboBox;
    traceList->addItems({"Books (SLL)", "Members (DLL)", "Transactions (CLL)"});
    traceList->setFixedWidth(170);
    traceEdit = new QLineEdit;
    traceEdit->setPlaceholderText("ID to find, e.g. B004");
    traceEdit->setFixedWidth(190);
    auto *traceBtn = UI::button("Trace", "primary");
    auto *clearBtn = UI::button("Clear", "secondary");
    tl->addWidget(traceList);
    tl->addWidget(traceEdit);
    tl->addWidget(traceBtn);
    tl->addWidget(clearBtn);
    traceResult = new QLabel;
    traceResult->setWordWrap(true);
    tl->addWidget(traceResult, 1);
    root->addWidget(traceCard);

    sll = new ListDiagram(ListDiagram::Kind::Singly, &lib);
    dll = new ListDiagram(ListDiagram::Kind::Doubly, &lib);
    cll = new ListDiagram(ListDiagram::Kind::Circular, &lib);

    root->addWidget(structureCard(
        "Singly Linked List", "Book records",
        "Each node stores one book and a single <b>next</b> pointer. The last node's next is NULL. "
        "New books are linked after the <b>tail</b>; deleting needs the previous node because a node cannot look back.",
        "<b>Insert at tail</b> O(1) &nbsp;·&nbsp; <b>Search / Update / Delete</b> O(n) &nbsp;·&nbsp; "
        "dot colour = availability (green full, amber partly issued, red none left)",
        Theme::Teal, Theme::TealSoft, sll, sllCount));

    root->addWidget(structureCard(
        "Doubly Linked List", "Member records",
        "Each node has a <b>prev</b> pointer (gold, lower arrow) and a <b>next</b> pointer (indigo, upper arrow), "
        "so the members table can be shown forwards or backwards. Both links are reconnected on delete.",
        "<b>Insert at tail</b> O(1) &nbsp;·&nbsp; <b>Delete found node</b> O(1) re-linking &nbsp;·&nbsp; "
        "<b>Search</b> O(n) &nbsp;·&nbsp; traversal in both directions",
        Theme::Indigo, Theme::IndigoSoft, dll, dllCount));

    root->addWidget(structureCard(
        "Circular Linked List", "Borrowing transactions",
        "The last node points back to the first, so there is no NULL. Only a <b>tail</b> pointer is stored; "
        "head is <b>tail-&gt;next</b>. Traversal uses a do-while loop that stops on reaching head again.",
        "<b>Insert after tail</b> O(1) &nbsp;·&nbsp; <b>Search / Return / Delete</b> O(n) &nbsp;·&nbsp; "
        "dot colour: amber issued, red overdue, green returned",
        Theme::Amber, Theme::AmberSoft, cll, cllCount));
    root->addStretch();

    connect(traceBtn, &QPushButton::clicked, this, &StructuresPage::onTrace);
    connect(traceEdit, &QLineEdit::returnPressed, this, &StructuresPage::onTrace);
    connect(clearBtn, &QPushButton::clicked, this, &StructuresPage::onClearTrace);

    refresh();
}

void StructuresPage::refresh()
{
    sll->refresh();
    dll->refresh();
    cll->refresh();
    sllCount->setText(QString("%1 node(s)").arg(lib.books().size()));
    dllCount->setText(QString("%1 node(s)").arg(lib.members().size()));
    cllCount->setText(QString("%1 node(s)").arg(lib.transactions().size()));
}

void StructuresPage::onTrace()
{
    const QString id = traceEdit->text().trimmed().toUpper();
    if (id.isEmpty()) {
        emit notify(false, "Enter an ID to trace.");
        return;
    }
    // Walk the chosen list exactly like a linear search, recording the path.
    QStringList path;
    bool found = false;
    const std::string key = id.toStdString();
    const int which = traceList->currentIndex();
    auto step = [&](const std::string &nodeId) {
        if (found) return;
        path << QString::fromStdString(nodeId);
        if (nodeId == key) found = true;
    };
    if (which == 0) lib.books().forEach([&](const Book &b) { step(b.id); });
    if (which == 1) lib.members().forEachForward([&](const Member &m) { step(m.id); });
    if (which == 2) lib.transactions().forEach([&](const Transaction &t) { step(t.id); });

    sll->setHighlight(which == 0 ? id : QString());
    dll->setHighlight(which == 1 ? id : QString());
    cll->setHighlight(which == 2 ? id : QString());

    const QString start = which == 2 ? "head (tail-&gt;next)" : "head";
    if (found) {
        traceResult->setText(QString("<span style='color:#16A34A'><b>Found %1</b></span> after <b>%2</b> "
                                     "comparison(s): %3 &rarr; %4")
                                 .arg(id).arg(path.size()).arg(start, path.join(" &rarr; ")));
    } else {
        traceResult->setText(QString("<span style='color:#DC2626'><b>%1 not found</b></span> after checking all "
                                     "<b>%2</b> node(s)%3")
                                 .arg(id).arg(path.size())
                                 .arg(which == 2 ? " (stopped on reaching head again)" : " (reached NULL)"));
    }
}

void StructuresPage::onClearTrace()
{
    traceEdit->clear();
    traceResult->clear();
    sll->setHighlight({});
    dll->setHighlight({});
    cll->setHighlight({});
}
