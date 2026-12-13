# Library Management System

Data Structures (209111) – Assignment 2
C++ · Qt Widgets · Singly, Doubly and Circular Linked Lists (all written by hand)

---

## How to run

**Qt Creator (recommended)**
1. Open Qt Creator → *File → Open File or Project* → choose `LibraryManagementSystem.pro`
   (or `CMakeLists.txt`, either works).
2. Select a kit (Qt 5.15 or any Qt 6, MinGW or MSVC) → **Configure Project**.
3. Press the green **Run** button (Ctrl + R).

The app starts with sample books, members and transactions so every screen has data.
Use **Clear all records** in the sidebar to start from empty, or **Reload sample data** to restore it.

**Linked-list tests (no Qt needed)**
```
cd tests
g++ -std=c++17 -I../core test_lists.cpp ../core/*.cpp -o test_lists
./test_lists          # 51 passed, 0 failed
```
With CMake, the `test_lists` target is built automatically.

---

## Project structure

```
LibraryManagementSystem/
├── main.cpp                  app start-up, font, style sheet
├── LibraryManagementSystem.pro   qmake project (Qt Creator)
├── CMakeLists.txt            CMake project (Qt 5 or 6)
├── core/                     DATA STRUCTURE LAYER (plain C++, no Qt)
│   ├── Records.h             Book, Member, Transaction structs + OpResult
│   ├── BookList.h/.cpp       Singly Linked List   (books)
│   ├── MemberList.h/.cpp     Doubly Linked List   (members)
│   ├── TransactionList.h/.cpp Circular Linked List (transactions)
│   └── Library.h/.cpp        business rules + validation
├── gui/                      GUI LAYER (Qt Widgets)
│   ├── MainWindow            sidebar, page stack, toast messages
│   ├── BasePage.h            common parent: signals dataChanged / notify
│   ├── DashboardPage.cpp     counters, donut chart, recent activity
│   ├── BooksPage.cpp         Book Management  → BookList
│   ├── MembersPage.cpp       Member Management → MemberList
│   ├── BorrowPage.cpp        Issue / Return   → TransactionList
│   ├── StructuresPage.cpp    live linked-list diagrams + search trace
│   ├── ListDiagram.cpp       draws nodes by following real pointers
│   ├── Widgets.cpp           cards, icons, pills, donut chart, toast
│   ├── Theme.h               colour palette + Qt style sheet
│   └── SampleData.cpp        demo records
└── tests/test_lists.cpp      console tests (Section 15 test cases)
```

The GUI never stores records itself. Tables are filled by **traversing the linked lists** every time
they refresh, so the lists are the only place records exist (Proposal §13).

---

## Mapping to the proposal

| Proposal section | Where it is implemented |
|---|---|
| §9.1 Singly Linked List – books | `core/BookList` – `insert` (at tail), `remove` (keeps `prev`), `findById`, `update`, `forEach` |
| §9.2 Doubly Linked List – members | `core/MemberList` – `insert`, `remove` (re-links `prev` and `next`), `forEachForward`, `forEachBackward` |
| §9.3 Circular Linked List – transactions | `core/TransactionList` – only a `tail` pointer, head = `tail->next`, `do…while` traversal that stops at head |
| §6.1 Book management | Books screen: Add, Update, Delete, Search (ID / title / author), Show All |
| §6.2 Member management | Members screen: Register, Update, Remove, Search (ID / name), forward + backward display |
| §6.3 Borrowing & returning | Borrowing screen: Issue (reduces availability), Return (restores it), remove completed records |
| §6.4 Dashboard & validation | Dashboard counters; `Library` rejects duplicate IDs, unavailable books, unregistered members, bad input |
| §11 GUI design | Five screens in a sidebar layout, consistent cards, tables, colour-coded status pills |
| §12–13 Workflow & integration | Button → Qt **signal** → **slot** → `Library` method → linked-list operation → `OpResult` → toast + table refresh |
| §15 Testing | `tests/test_lists.cpp` covers every listed test case plus edge cases (delete head / tail / last node) |

### Validation rules (all in `Library.cpp`)
- IDs must look like `B001`, `M001`, `T001` (prefix letter followed by digits) and must be unique.
- Book quantity is 1–999, and cannot be set below the number of copies currently issued.
- Contact must be a phone number (7–15 digits) or an e-mail address.
- A book can't be issued with no copies left or to an unregistered member.
- A book with issued copies can't be deleted, and neither can a member with books on loan.
- A transaction can't be returned twice, and only returned transactions can be removed.
- Empty lists show a clear "list is empty (head = nullptr)" message in the table.

### Extras beyond the proposal
- **Data Structures screen**: diagrams of the three lists, drawn by following the real `next`/`prev`
  pointers, plus a **search trace** that highlights each node visited and counts the comparisons.
- Due dates (14-day loan), **overdue** detection, and late-return labelling.
- Auto-suggested next free ID on every form.

---

## Viva quick notes

- **Why a tail pointer in the SLL?** It makes insertion at the end O(1) instead of O(n).
- **Why does SLL delete keep `prev`?** A singly linked node can't look back, so the previous node is needed to bypass the deleted one.
- **DLL delete:** `target->prev->next = target->next` and `target->next->prev = target->prev`, with special cases when deleting the head or tail.
- **Why only `tail` in the CLL?** `tail->next` *is* the head, so both ends are reachable in O(1).
- **Why `do…while`?** A circular list has no NULL, so the loop must run once and then stop when it reaches the start node again.
- **CLL `clear()`:** it first breaks the circle (`tail->next = nullptr`), then deletes the nodes like a normal list.
- **Copy constructors are deleted** in all three lists so two objects can never free the same nodes (no double delete).
- Tests were also run with AddressSanitizer: no leaks and no invalid memory access.
