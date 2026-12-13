#include "Library.h"

#include <cctype>
#include <cstdio>

// ------------------------------------------------------------------ helpers

std::string Library::trim(const std::string &s)
{
    size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start])))
        ++start;
    size_t end = s.size();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1])))
        --end;
    return s.substr(start, end - start);
}

std::string Library::toUpper(std::string s)
{
    for (char &c : s)
        c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    return s;
}

// A valid ID is the prefix letter followed by 1-6 digits, e.g. B001, M12, T0005.
bool Library::isValidId(const std::string &id, char prefix)
{
    if (id.size() < 2 || id.size() > 7 || id[0] != prefix)
        return false;
    for (size_t i = 1; i < id.size(); ++i)
        if (!std::isdigit(static_cast<unsigned char>(id[i])))
            return false;
    return true;
}

static int numericPart(const std::string &id)
{
    int n = 0;
    for (size_t i = 1; i < id.size(); ++i)
        if (std::isdigit(static_cast<unsigned char>(id[i])))
            n = n * 10 + (id[i] - '0');
    return n;
}

std::string Library::nextId(char prefix) const
{
    int maxN = 0;
    auto consider = [&](const std::string &id) {
        if (!id.empty() && id[0] == prefix) {
            int n = numericPart(id);
            if (n > maxN) maxN = n;
        }
    };
    if (prefix == 'B') bookList.forEach([&](const Book &b) { consider(b.id); });
    if (prefix == 'M') memberList.forEachForward([&](const Member &m) { consider(m.id); });
    if (prefix == 'T') txList.forEach([&](const Transaction &t) { consider(t.id); });

    char buf[16];
    std::snprintf(buf, sizeof(buf), "%c%03d", prefix, maxN + 1);
    return buf;
}

// ------------------------------------------------------------------ books

OpResult Library::addBook(const std::string &rawId, const std::string &rawTitle,
                          const std::string &rawAuthor, int quantity)
{
    const std::string id = toUpper(trim(rawId));
    const std::string title = trim(rawTitle);
    const std::string author = trim(rawAuthor);

    if (id.empty() || title.empty() || author.empty())
        return OpResult::failure("Please fill in Book ID, Title and Author.");
    if (!isValidId(id, 'B'))
        return OpResult::failure("Book ID must look like B001 (letter B followed by digits).");
    if (quantity < 1 || quantity > 999)
        return OpResult::failure("Quantity must be between 1 and 999.");
    if (bookList.findById(id))
        return OpResult::failure("A book with ID " + id + " already exists. IDs must be unique.");

    Book b;
    b.id = id;
    b.title = title;
    b.author = author;
    b.totalQuantity = quantity;
    b.availableQuantity = quantity;
    bookList.insert(b);
    return OpResult::success("Book \"" + title + "\" added as a new node in the singly linked list.");
}

OpResult Library::updateBook(const std::string &rawId, const std::string &rawTitle,
                             const std::string &rawAuthor, int quantity)
{
    const std::string id = toUpper(trim(rawId));
    const std::string title = trim(rawTitle);
    const std::string author = trim(rawAuthor);

    if (id.empty())
        return OpResult::failure("Enter the ID of the book you want to update.");
    const Book *b = bookList.findById(id);
    if (!b)
        return OpResult::failure("Book " + id + " was not found.");
    if (title.empty() || author.empty())
        return OpResult::failure("Title and Author cannot be empty.");
    if (quantity < 1 || quantity > 999)
        return OpResult::failure("Quantity must be between 1 and 999.");

    const int issued = b->totalQuantity - b->availableQuantity;
    if (quantity < issued)
        return OpResult::failure(std::to_string(issued) + " copies of " + id +
                                 " are issued right now, so the total cannot be less than " +
                                 std::to_string(issued) + ".");

    bookList.update(id, title, author, quantity);
    return OpResult::success("Book " + id + " updated.");
}

OpResult Library::deleteBook(const std::string &rawId)
{
    const std::string id = toUpper(trim(rawId));
    if (id.empty())
        return OpResult::failure("Enter or select the book you want to delete.");
    if (!bookList.findById(id))
        return OpResult::failure("Book " + id + " was not found.");
    if (txList.activeForBook(id) > 0)
        return OpResult::failure("Book " + id + " still has copies issued. Process the returns first.");

    bookList.remove(id);
    return OpResult::success("Book " + id + " deleted and its node unlinked from the list.");
}

// ------------------------------------------------------------------ members

static bool looksLikeContact(const std::string &c)
{
    // Accept a phone number (digits, +, -, spaces, at least 7 digits)
    // or an e-mail address (something@something.something).
    int digits = 0;
    bool phoneChars = true;
    for (char ch : c) {
        if (std::isdigit(static_cast<unsigned char>(ch))) ++digits;
        else if (ch != '+' && ch != '-' && ch != ' ') phoneChars = false;
    }
    if (phoneChars && digits >= 7 && digits <= 15)
        return true;

    const size_t at = c.find('@');
    if (at == std::string::npos || at == 0) return false;
    const size_t dot = c.find('.', at);
    return dot != std::string::npos && dot > at + 1 && dot < c.size() - 1 &&
           c.find(' ') == std::string::npos;
}

OpResult Library::addMember(const std::string &rawId, const std::string &rawName,
                            const std::string &rawContact)
{
    const std::string id = toUpper(trim(rawId));
    const std::string name = trim(rawName);
    const std::string contact = trim(rawContact);

    if (id.empty() || name.empty() || contact.empty())
        return OpResult::failure("Please fill in Member ID, Name and Contact.");
    if (!isValidId(id, 'M'))
        return OpResult::failure("Member ID must look like M001 (letter M followed by digits).");
    if (!looksLikeContact(contact))
        return OpResult::failure("Contact must be a phone number (7-15 digits) or a valid e-mail.");
    if (memberList.findById(id))
        return OpResult::failure("A member with ID " + id + " is already registered.");

    Member m;
    m.id = id;
    m.name = name;
    m.contact = contact;
    memberList.insert(m);
    return OpResult::success("Member " + name + " registered in the doubly linked list.");
}

OpResult Library::updateMember(const std::string &rawId, const std::string &rawName,
                               const std::string &rawContact)
{
    const std::string id = toUpper(trim(rawId));
    const std::string name = trim(rawName);
    const std::string contact = trim(rawContact);

    if (id.empty())
        return OpResult::failure("Enter the ID of the member you want to update.");
    if (!memberList.findById(id))
        return OpResult::failure("Member " + id + " was not found.");
    if (name.empty() || contact.empty())
        return OpResult::failure("Name and Contact cannot be empty.");
    if (!looksLikeContact(contact))
        return OpResult::failure("Contact must be a phone number (7-15 digits) or a valid e-mail.");

    memberList.update(id, name, contact);
    return OpResult::success("Member " + id + " updated.");
}

OpResult Library::deleteMember(const std::string &rawId)
{
    const std::string id = toUpper(trim(rawId));
    if (id.empty())
        return OpResult::failure("Enter or select the member you want to remove.");
    if (!memberList.findById(id))
        return OpResult::failure("Member " + id + " was not found.");
    const int active = txList.activeForMember(id);
    if (active > 0)
        return OpResult::failure("Member " + id + " still has " + std::to_string(active) +
                                 " book(s) to return, so the record cannot be removed.");

    memberList.remove(id);
    return OpResult::success("Member " + id + " removed; neighbouring nodes were reconnected.");
}

// ------------------------------------------------------------------ transactions

OpResult Library::issueBook(const std::string &rawTxId, const std::string &rawBookId,
                            const std::string &rawMemberId, const std::string &borrowDate,
                            const std::string &dueDate)
{
    const std::string txId = toUpper(trim(rawTxId));
    const std::string bookId = toUpper(trim(rawBookId));
    const std::string memberId = toUpper(trim(rawMemberId));

    if (txId.empty() || bookId.empty() || memberId.empty())
        return OpResult::failure("Transaction ID, Book ID and Member ID are all required.");
    if (!isValidId(txId, 'T'))
        return OpResult::failure("Transaction ID must look like T001.");
    if (txList.findById(txId))
        return OpResult::failure("Transaction " + txId + " already exists. Use a new ID.");

    Book *book = bookList.findById(bookId);
    if (!book)
        return OpResult::failure("Book " + bookId + " does not exist.");
    if (!memberList.findById(memberId))
        return OpResult::failure("Member " + memberId + " is not registered. Register the member first.");
    if (book->availableQuantity <= 0)
        return OpResult::failure("No copy of \"" + book->title + "\" is available right now.");
    if (dueDate < borrowDate)
        return OpResult::failure("Due date cannot be before the borrowing date.");

    Transaction t;
    t.id = txId;
    t.bookId = bookId;
    t.memberId = memberId;
    t.borrowDate = borrowDate;
    t.dueDate = dueDate;
    t.status = TxStatus::Issued;
    txList.insert(t);
    book->availableQuantity -= 1;           // keep availability in sync

    return OpResult::success("\"" + book->title + "\" issued to " + memberId + " (" + txId +
                             "). Copies left: " + std::to_string(book->availableQuantity) + ".");
}

OpResult Library::returnBook(const std::string &rawTxId, const std::string &returnDate)
{
    const std::string txId = toUpper(trim(rawTxId));
    if (txId.empty())
        return OpResult::failure("Enter or select the transaction to return.");
    Transaction *t = txList.findById(txId);
    if (!t)
        return OpResult::failure("Transaction " + txId + " was not found.");
    if (t->status == TxStatus::Returned)
        return OpResult::failure("Transaction " + txId + " has already been returned.");
    if (returnDate < t->borrowDate)
        return OpResult::failure("Return date cannot be before the borrowing date.");

    txList.markReturned(txId, returnDate);
    if (Book *b = bookList.findById(t->bookId))
        if (b->availableQuantity < b->totalQuantity)
            b->availableQuantity += 1;      // restore the copy

    const bool late = returnDate > t->dueDate;
    return OpResult::success("Book " + t->bookId + " returned" +
                             std::string(late ? " (late)" : " on time") +
                             ". Availability restored.");
}

OpResult Library::deleteTransaction(const std::string &rawTxId)
{
    const std::string txId = toUpper(trim(rawTxId));
    if (txId.empty())
        return OpResult::failure("Select the transaction record to remove.");
    const Transaction *t = txList.findById(txId);
    if (!t)
        return OpResult::failure("Transaction " + txId + " was not found.");
    if (t->status == TxStatus::Issued)
        return OpResult::failure("Only completed (returned) transactions can be removed.");

    txList.remove(txId);
    return OpResult::success("Transaction " + txId + " removed from the circular list.");
}

void Library::clearAll()
{
    txList.clear();
    memberList.clear();
    bookList.clear();
}
