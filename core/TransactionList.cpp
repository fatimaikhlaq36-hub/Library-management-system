#include "TransactionList.h"

TransactionList::TransactionList() : tail(nullptr), count(0) {}

TransactionList::~TransactionList() { clear(); }

bool TransactionList::insert(const Transaction &tx)
{
    if (findById(tx.id) != nullptr)
        return false;                       // duplicate ID

    TxNode *node = new TxNode(tx);
    if (tail == nullptr) {
        node->next = node;                  // single node points to itself
        tail = node;
    } else {
        node->next = tail->next;            // new node -> current head
        tail->next = node;                  // old tail -> new node
        tail = node;                        // new node becomes tail
    }
    ++count;
    return true;
}

bool TransactionList::remove(const std::string &id)
{
    if (tail == nullptr)
        return false;

    TxNode *prev = tail;
    TxNode *cur = tail->next;               // start at head
    do {
        if (cur->data.id == id) {
            if (cur == prev) {              // only one node in the list
                tail = nullptr;
            } else {
                prev->next = cur->next;     // bypass the node
                if (cur == tail)            // removing tail: previous becomes tail
                    tail = prev;
            }
            delete cur;
            --count;
            return true;
        }
        prev = cur;
        cur = cur->next;
    } while (cur != tail->next);            // stop after one full circle
    return false;
}

Transaction *TransactionList::findById(const std::string &id)
{
    if (tail == nullptr)
        return nullptr;
    TxNode *cur = tail->next;
    do {
        if (cur->data.id == id)
            return &cur->data;
        cur = cur->next;
    } while (cur != tail->next);
    return nullptr;
}

const Transaction *TransactionList::findById(const std::string &id) const
{
    return const_cast<TransactionList *>(this)->findById(id);
}

bool TransactionList::markReturned(const std::string &id, const std::string &returnDate)
{
    Transaction *t = findById(id);
    if (t == nullptr || t->status == TxStatus::Returned)
        return false;
    t->status = TxStatus::Returned;
    t->returnDate = returnDate;
    return true;
}

void TransactionList::clear()
{
    if (tail == nullptr)
        return;
    TxNode *cur = tail->next;
    tail->next = nullptr;                   // break the circle so the loop can end
    while (cur != nullptr) {
        TxNode *next = cur->next;
        delete cur;
        cur = next;
    }
    tail = nullptr;
    count = 0;
}

int TransactionList::activeCount() const
{
    int n = 0;
    forEach([&n](const Transaction &t) { if (t.status == TxStatus::Issued) ++n; });
    return n;
}

int TransactionList::activeForMember(const std::string &memberId) const
{
    int n = 0;
    forEach([&](const Transaction &t) {
        if (t.status == TxStatus::Issued && t.memberId == memberId) ++n;
    });
    return n;
}

int TransactionList::activeForBook(const std::string &bookId) const
{
    int n = 0;
    forEach([&](const Transaction &t) {
        if (t.status == TxStatus::Issued && t.bookId == bookId) ++n;
    });
    return n;
}
