#ifndef MEMBERLIST_H
#define MEMBERLIST_H

#include "Records.h"

// ===========================================================================
//  DOUBLY LINKED LIST  -  Member records
//
//   nullptr <- [prev|M001|next] <-> [prev|M002|next] <-> [prev|M003|next] -> nullptr
//                 ^ head                                     ^ tail
//
//  Every node has a pointer to the previous AND the next node, so the list
//  can be traversed in both directions.  Insertion and deletion must keep
//  both links consistent.
// ===========================================================================

struct MemberNode {
    Member data;
    MemberNode *prev;
    MemberNode *next;
    explicit MemberNode(const Member &m) : data(m), prev(nullptr), next(nullptr) {}
};

class MemberList {
public:
    MemberList();
    ~MemberList();
    MemberList(const MemberList &) = delete;
    MemberList &operator=(const MemberList &) = delete;

    bool insert(const Member &member);              // append at tail
    bool remove(const std::string &id);             // reconnect neighbours, delete node
    Member *findById(const std::string &id);
    const Member *findById(const std::string &id) const;
    bool update(const std::string &id, const std::string &name, const std::string &contact);
    void clear();

    bool isEmpty() const { return head == nullptr; }
    int size() const { return count; }
    const MemberNode *first() const { return head; }
    const MemberNode *last() const { return tail; }

    // head -> tail using the next pointers
    template <typename Visitor>
    void forEachForward(Visitor visit) const {
        for (MemberNode *cur = head; cur != nullptr; cur = cur->next)
            visit(cur->data);
    }

    // tail -> head using the prev pointers
    template <typename Visitor>
    void forEachBackward(Visitor visit) const {
        for (MemberNode *cur = tail; cur != nullptr; cur = cur->prev)
            visit(cur->data);
    }

private:
    MemberNode *findNode(const std::string &id) const;

    MemberNode *head;
    MemberNode *tail;
    int count;
};

#endif // MEMBERLIST_H
