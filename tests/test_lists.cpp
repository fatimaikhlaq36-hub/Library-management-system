// ===========================================================================
//  Console tests for the three linked lists and the Library rules.
//  Covers every test case listed in Section 15 of the proposal.
//
//  Build without Qt (from the tests folder):
//     g++ -std=c++17 -I../core test_lists.cpp ../core/*.cpp -o test_lists
//     ./test_lists
// ===========================================================================

#include "Library.h"

#include <iostream>
#include <string>

static int passed = 0, failed = 0;

static void check(bool condition, const std::string &name)
{
    if (condition) { ++passed; std::cout << "  [PASS] " << name << "\n"; }
    else           { ++failed; std::cout << "  [FAIL] " << name << "\n"; }
}

static void testSinglyLinkedList()
{
    std::cout << "\nSingly Linked List (books)\n";
    BookList list;
    check(list.isEmpty(), "new list is empty");
    check(list.insert({"B001", "A", "X", 2, 2}), "insert first node");
    check(list.insert({"B002", "B", "Y", 1, 1}), "insert second node");
    check(list.insert({"B003", "C", "Z", 1, 1}), "insert third node");
    check(!list.insert({"B002", "dup", "dup", 1, 1}), "duplicate ID rejected");
    check(list.size() == 3, "size is 3");

    std::string order;
    list.forEach([&](const Book &b) { order += b.id + " "; });
    check(order == "B001 B002 B003 ", "traversal keeps insertion order");

    check(list.remove("B002"), "delete middle node");
    check(list.first()->next->data.id == "B003", "head now links straight to B003");
    check(list.remove("B001"), "delete head node");
    check(list.remove("B003"), "delete tail node");
    check(list.isEmpty(), "list empty after deleting all nodes");
    check(!list.remove("B009"), "deleting a missing node fails");
    check(list.insert({"B004", "D", "W", 1, 1}) && list.size() == 1,
          "insert after emptying (tail was reset correctly)");
}

static void testDoublyLinkedList()
{
    std::cout << "\nDoubly Linked List (members)\n";
    MemberList list;
    list.insert({"M001", "Ali", "03001234567"});
    list.insert({"M002", "Sara", "03111234567"});
    list.insert({"M003", "Omar", "omar@mail.com"});

    std::string fwd, bwd;
    list.forEachForward([&](const Member &m) { fwd += m.id + " "; });
    list.forEachBackward([&](const Member &m) { bwd += m.id + " "; });
    check(fwd == "M001 M002 M003 ", "forward traversal (next pointers)");
    check(bwd == "M003 M002 M001 ", "backward traversal (prev pointers)");

    check(list.remove("M002"), "delete middle node");
    check(list.first()->next == list.last() && list.last()->prev == list.first(),
          "both links reconnected around the deleted node");
    check(list.remove("M001"), "delete head node");
    check(list.first() == list.last() && list.first()->prev == nullptr,
          "remaining node has no prev");
    check(list.remove("M003") && list.isEmpty(), "delete last node, list empty");
}

static void testCircularLinkedList()
{
    std::cout << "\nCircular Linked List (transactions)\n";
    TransactionList list;
    Transaction t;
    t.bookId = "B001"; t.memberId = "M001"; t.borrowDate = "2026-01-01"; t.dueDate = "2026-01-15";

    t.id = "T001"; check(list.insert(t), "insert first node");
    check(list.headNode()->next == list.headNode(), "single node points to itself");
    t.id = "T002"; list.insert(t);
    t.id = "T003"; list.insert(t);

    int visits = 0;
    list.forEach([&](const Transaction &) { ++visits; });
    check(visits == 3, "traversal stops after one full circle (no infinite loop)");

    const TxNode *head = list.headNode();
    check(head->next->next->next == head, "last node links back to the head");

    check(list.markReturned("T002", "2026-01-10"), "mark transaction returned");
    check(!list.markReturned("T002", "2026-01-10"), "cannot return twice");
    check(list.activeCount() == 2, "active count is 2");

    check(list.remove("T003"), "delete tail node");
    check(list.headNode()->next->next == list.headNode(), "circle still closed after deleting tail");
    check(list.remove("T001"), "delete head node");
    check(list.remove("T002") && list.isEmpty(), "delete last node, list empty");
    check(!list.remove("T009"), "deleting from an empty list fails safely");
}

static void testProposalCases()
{
    std::cout << "\nProposal test cases (Section 15)\n";
    Library lib;

    check(lib.addBook("B001", "Clean Code", "Robert C. Martin", 1).ok, "Add a new book");
    check(!lib.addBook("b001", "Copy", "Someone", 1).ok, "Add a duplicate book ID -> rejected");
    check(lib.books().findById("B001") != nullptr, "Search for an existing book");
    check(lib.books().findById("B999") == nullptr, "Search for a missing book -> not found");
    check(lib.addMember("M001", "Ayesha Khan", "0300-1234567").ok, "Register a member");
    check(!lib.addMember("M002", "Bad Contact", "abc").ok, "Invalid contact -> rejected");

    OpResult issue = lib.issueBook("T001", "B001", "M001", "2026-12-01", "2026-12-15");
    check(issue.ok && lib.books().findById("B001")->availableQuantity == 0,
          "Issue an available book -> quantity reduced");
    check(!lib.issueBook("T002", "B001", "M001", "2026-12-01", "2026-12-15").ok,
          "Issue an unavailable book -> rejected");
    check(!lib.issueBook("T003", "B001", "M404", "2026-12-01", "2026-12-15").ok,
          "Issue to an unregistered member -> rejected");
    check(!lib.deleteMember("M001").ok, "Member with a borrowed book cannot be removed");
    check(!lib.deleteBook("B001").ok, "Book with issued copies cannot be deleted");

    check(lib.returnBook("T001", "2026-12-10").ok &&
          lib.books().findById("B001")->availableQuantity == 1,
          "Return a book -> status updated, quantity restored");
    check(!lib.returnBook("T001", "2026-12-10").ok, "Return the same transaction twice -> rejected");

    check(lib.deleteBook("B001").ok, "Delete a book");
    check(lib.books().isEmpty(), "Display an empty list -> list reports empty");
    check(!lib.addBook("", "", "", 0).ok, "Enter invalid information -> rejected");
    check(!lib.addBook("X12", "T", "A", 1).ok, "Badly formatted ID -> rejected");
    check(lib.nextId('T') == "T002", "Next transaction ID is suggested");
}

int main()
{
    std::cout << "Library Management System - linked list tests\n";
    testSinglyLinkedList();
    testDoublyLinkedList();
    testCircularLinkedList();
    testProposalCases();
    std::cout << "\n" << passed << " passed, " << failed << " failed\n";
    return failed == 0 ? 0 : 1;
}
