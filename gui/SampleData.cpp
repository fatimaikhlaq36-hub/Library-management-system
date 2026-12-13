#include "SampleData.h"
#include "../core/Library.h"

#include <QDate>

static std::string daysAgo(int n)
{
    return QDate::currentDate().addDays(-n).toString(Qt::ISODate).toStdString();
}

void loadSampleData(Library &lib)
{
    lib.clearAll();

    struct B { const char *id, *title, *author; int qty; };
    const B books[] = {
        {"B001", "Introduction to Algorithms", "Thomas H. Cormen", 4},
        {"B002", "Data Structures and Algorithm Analysis in C++", "Mark Allen Weiss", 3},
        {"B003", "The C++ Programming Language", "Bjarne Stroustrup", 2},
        {"B004", "Clean Code", "Robert C. Martin", 3},
        {"B005", "Operating System Concepts", "Abraham Silberschatz", 2},
        {"B006", "Computer Networking: A Top-Down Approach", "James F. Kurose", 2},
        {"B007", "Database System Concepts", "Henry F. Korth", 2},
        {"B008", "Discrete Mathematics and Its Applications", "Kenneth H. Rosen", 3},
        {"B009", "Artificial Intelligence: A Modern Approach", "Stuart Russell", 1},
        {"B010", "The Pragmatic Programmer", "Andrew Hunt", 2},
        {"B011", "Design Patterns", "Erich Gamma", 1},
        {"B012", "Pride and Prejudice", "Jane Austen", 2},
    };
    for (const B &b : books)
        lib.addBook(b.id, b.title, b.author, b.qty);

    struct M { const char *id, *name, *contact; };
    const M members[] = {
        {"M001", "Ayesha Siddiqui", "0300-5123478"},
        {"M002", "Hamza Qureshi", "hamza.qureshi@mail.com"},
        {"M003", "Zainab Malik", "0321-7745012"},
        {"M004", "Usman Tariq", "0333-2290461"},
        {"M005", "Maryam Javed", "maryam.javed@mail.com"},
        {"M006", "Bilal Ahmed", "0345-6612093"},
        {"M007", "Hira Naveed", "0312-4407788"},
        {"M008", "Saad Rehman", "0301-9921534"},
    };
    for (const M &m : members)
        lib.addMember(m.id, m.name, m.contact);

    // id, book, member, borrowed N days ago, returned N days ago (-1 = still issued)
    struct T { const char *id, *book, *member; int borrowedAgo; int returnedAgo; };
    const T txs[] = {
        {"T001", "B004", "M001", 30, 20},
        {"T002", "B001", "M002", 26, 10},   // returned late
        {"T003", "B009", "M003", 21, -1},   // overdue
        {"T004", "B002", "M004", 18, -1},   // overdue
        {"T005", "B004", "M005", 12, 4},
        {"T006", "B003", "M001", 9, -1},
        {"T007", "B011", "M006", 6, -1},
        {"T008", "B001", "M007", 4, -1},
        {"T009", "B006", "M002", 2, -1},
        {"T010", "B012", "M008", 1, -1},
    };
    for (const T &t : txs) {
        lib.issueBook(t.id, t.book, t.member, daysAgo(t.borrowedAgo),
                      daysAgo(t.borrowedAgo - Library::LOAN_PERIOD_DAYS));
        if (t.returnedAgo >= 0)
            lib.returnBook(t.id, daysAgo(t.returnedAgo));
    }
}
