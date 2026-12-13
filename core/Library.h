#ifndef LIBRARY_H
#define LIBRARY_H

#include "BookList.h"
#include "MemberList.h"
#include "TransactionList.h"

// ===========================================================================
//  Library  -  the "business logic" layer.
//
//  It owns the three linked lists and enforces every rule from the proposal
//  (unique IDs, no issuing unavailable books, no issuing to unregistered
//  members, keeping availability in sync, ...).  The GUI never touches the
//  lists directly for changes: it calls these methods and shows the returned
//  OpResult message.
// ===========================================================================

class Library {
public:
    static const int LOAN_PERIOD_DAYS = 14;

    // ---------- Books (Singly Linked List) ----------
    OpResult addBook(const std::string &id, const std::string &title,
                     const std::string &author, int quantity);
    OpResult updateBook(const std::string &id, const std::string &title,
                        const std::string &author, int quantity);
    OpResult deleteBook(const std::string &id);

    // ---------- Members (Doubly Linked List) ----------
    OpResult addMember(const std::string &id, const std::string &name, const std::string &contact);
    OpResult updateMember(const std::string &id, const std::string &name, const std::string &contact);
    OpResult deleteMember(const std::string &id);

    // ---------- Transactions (Circular Linked List) ----------
    OpResult issueBook(const std::string &txId, const std::string &bookId,
                       const std::string &memberId, const std::string &borrowDate,
                       const std::string &dueDate);
    OpResult returnBook(const std::string &txId, const std::string &returnDate);
    OpResult deleteTransaction(const std::string &txId);

    // Suggest the next free ID with the given prefix, e.g. "T007".
    std::string nextId(char prefix) const;

    void clearAll();

    BookList &books() { return bookList; }
    MemberList &members() { return memberList; }
    TransactionList &transactions() { return txList; }
    const BookList &books() const { return bookList; }
    const MemberList &members() const { return memberList; }
    const TransactionList &transactions() const { return txList; }

    // Input helpers (shared by every module)
    static std::string trim(const std::string &s);
    static std::string toUpper(std::string s);
    static bool isValidId(const std::string &id, char prefix);

private:
    BookList bookList;
    MemberList memberList;
    TransactionList txList;
};

#endif // LIBRARY_H
