#ifndef RECORDS_H
#define RECORDS_H

#include <string>

// ---------------------------------------------------------------------------
//  Plain record types stored inside the linked-list nodes.
//  The core layer uses only standard C++ (no Qt) so the data structures can
//  be explained, tested and reused independently of the GUI.
// ---------------------------------------------------------------------------

struct Book {
    std::string id;          // unique, e.g. "B001"
    std::string title;
    std::string author;
    int totalQuantity = 0;   // copies owned by the library
    int availableQuantity = 0; // copies currently on the shelf
};

struct Member {
    std::string id;          // unique, e.g. "M001"
    std::string name;
    std::string contact;     // phone number or e-mail
};

enum class TxStatus { Issued, Returned };

struct Transaction {
    std::string id;          // unique, e.g. "T001"
    std::string bookId;
    std::string memberId;
    std::string borrowDate;  // ISO format yyyy-MM-dd
    std::string dueDate;     // ISO format yyyy-MM-dd
    std::string returnDate;  // empty while the book is still issued
    TxStatus status = TxStatus::Issued;
};

// Result object returned by every operation so the GUI can show a message.
struct OpResult {
    bool ok;
    std::string message;
    static OpResult success(const std::string &m) { return {true, m}; }
    static OpResult failure(const std::string &m) { return {false, m}; }
};

#endif // RECORDS_H
