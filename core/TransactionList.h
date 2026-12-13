#ifndef TRANSACTIONLIST_H
#define TRANSACTIONLIST_H

#include "Records.h"

// ===========================================================================
//  CIRCULAR LINKED LIST  -  Borrowing transactions
//
//        +--------------------------------------------+
//        v                                            |
//     [T001|next] -> [T002|next] -> [T003|next] ------+
//                                       ^ tail
//
//  The last node points back to the first one, so there is no nullptr at the
//  end.  We keep only a TAIL pointer: the head is always tail->next, which
//  gives O(1) access to both ends.  Every traversal uses a do-while loop that
//  stops when it comes back to the starting node, preventing an infinite loop.
// ===========================================================================

struct TxNode {
    Transaction data;
    TxNode *next;
    explicit TxNode(const Transaction &t) : data(t), next(nullptr) {}
};

class TransactionList {
public:
    TransactionList();
    ~TransactionList();
    TransactionList(const TransactionList &) = delete;
    TransactionList &operator=(const TransactionList &) = delete;

    bool insert(const Transaction &tx);             // add after tail, becomes new tail
    bool remove(const std::string &id);
    Transaction *findById(const std::string &id);
    const Transaction *findById(const std::string &id) const;
    bool markReturned(const std::string &id, const std::string &returnDate);
    void clear();

    bool isEmpty() const { return tail == nullptr; }
    int size() const { return count; }
    const TxNode *headNode() const { return tail ? tail->next : nullptr; }

    // Circular traversal: start at head, stop when we are back at head.
    template <typename Visitor>
    void forEach(Visitor visit) const {
        if (tail == nullptr)
            return;
        TxNode *start = tail->next;
        TxNode *cur = start;
        do {
            visit(cur->data);
            cur = cur->next;
        } while (cur != start);
    }

    int activeCount() const;
    int activeForMember(const std::string &memberId) const;
    int activeForBook(const std::string &bookId) const;

private:
    TxNode *tail;
    int count;
};

#endif // TRANSACTIONLIST_H
