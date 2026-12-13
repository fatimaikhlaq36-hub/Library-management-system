#ifndef PAGES_H
#define PAGES_H

#include "BasePage.h"

class QComboBox;
class QDateEdit;
class QLabel;
class QLineEdit;
class QPushButton;
class QSpinBox;
class QTableWidget;
class StatCard;
class DonutChart;
class ListDiagram;

// ============================================================ Dashboard
class DashboardPage : public BasePage {
    Q_OBJECT
public:
    explicit DashboardPage(Library &lib, QWidget *parent = nullptr);
    void refresh() override;

private:
    StatCard *booksCard, *membersCard, *issuedCard, *availableCard;
    DonutChart *donut;
    QTableWidget *recentTable;
    QTableWidget *attentionTable;
    QLabel *sllChip, *dllChip, *cllChip;
};

// ============================================================ Books (Singly Linked List)
class BooksPage : public BasePage {
    Q_OBJECT
public:
    explicit BooksPage(Library &lib, QWidget *parent = nullptr);
    void refresh() override;

private slots:
    void onAdd();
    void onUpdate();
    void onDelete();
    void onClearForm();
    void onSearch();
    void onShowAll();
    void onRowSelected();

private:
    QString selectedId() const;

    QLineEdit *idEdit, *titleEdit, *authorEdit, *searchEdit;
    QSpinBox *qtyEdit;
    QComboBox *searchField;
    QTableWidget *table;
    QLabel *footer;
    QString filterText;   // empty = show all
    int filterField = 0;  // 0 all, 1 id, 2 title, 3 author
};

// ============================================================ Members (Doubly Linked List)
class MembersPage : public BasePage {
    Q_OBJECT
public:
    explicit MembersPage(Library &lib, QWidget *parent = nullptr);
    void refresh() override;

private slots:
    void onAdd();
    void onUpdate();
    void onDelete();
    void onClearForm();
    void onSearch();
    void onShowAll();
    void onRowSelected();

private:
    QString selectedId() const;

    QLineEdit *idEdit, *nameEdit, *contactEdit, *searchEdit;
    QComboBox *searchField;
    QPushButton *forwardBtn, *backwardBtn;
    QTableWidget *table;
    QLabel *footer;
    QString filterText;
    int filterField = 0;  // 0 all, 1 id, 2 name
    bool backward = false;
};

// ============================================================ Borrowing (Circular Linked List)
class BorrowPage : public BasePage {
    Q_OBJECT
public:
    explicit BorrowPage(Library &lib, QWidget *parent = nullptr);
    void refresh() override;

private slots:
    void onIssue();
    void onReturn();
    void onDeleteRecord();
    void onRowSelected();
    void updateReturnInfo();

private:
    void fillCombos();

    QLineEdit *txIdEdit, *returnIdEdit, *filterEdit;
    QComboBox *bookCombo, *memberCombo;
    QDateEdit *borrowDate, *dueDate, *returnDate;
    QLabel *returnInfo, *footer;
    QPushButton *filterBtns[4];
    QTableWidget *table;
    int statusFilter = 0;  // 0 all, 1 active, 2 overdue, 3 returned
};

// ============================================================ Data structure visualiser
class StructuresPage : public BasePage {
    Q_OBJECT
public:
    explicit StructuresPage(Library &lib, QWidget *parent = nullptr);
    void refresh() override;

private slots:
    void onTrace();
    void onClearTrace();

private:
    ListDiagram *sll, *dll, *cll;
    QLabel *sllCount, *dllCount, *cllCount, *traceResult;
    QComboBox *traceList;
    QLineEdit *traceEdit;
};

#endif // PAGES_H
