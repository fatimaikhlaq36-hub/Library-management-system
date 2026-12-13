#include "MemberList.h"

MemberList::MemberList() : head(nullptr), tail(nullptr), count(0) {}

MemberList::~MemberList() { clear(); }

MemberNode *MemberList::findNode(const std::string &id) const
{
    for (MemberNode *cur = head; cur != nullptr; cur = cur->next)
        if (cur->data.id == id)
            return cur;
    return nullptr;
}

bool MemberList::insert(const Member &member)
{
    if (findNode(member.id) != nullptr)
        return false;                        // duplicate ID

    MemberNode *node = new MemberNode(member);
    if (head == nullptr) {                   // empty list
        head = tail = node;
    } else {
        node->prev = tail;                   // new node points back to old tail
        tail->next = node;                   // old tail points forward to new node
        tail = node;
    }
    ++count;
    return true;
}

bool MemberList::remove(const std::string &id)
{
    MemberNode *target = findNode(id);
    if (target == nullptr)
        return false;

    // Fix the link coming INTO the target from the left
    if (target->prev != nullptr)
        target->prev->next = target->next;
    else
        head = target->next;                 // target was the head

    // Fix the link coming INTO the target from the right
    if (target->next != nullptr)
        target->next->prev = target->prev;
    else
        tail = target->prev;                 // target was the tail

    delete target;
    --count;
    return true;
}

Member *MemberList::findById(const std::string &id)
{
    MemberNode *n = findNode(id);
    return n ? &n->data : nullptr;
}

const Member *MemberList::findById(const std::string &id) const
{
    MemberNode *n = findNode(id);
    return n ? &n->data : nullptr;
}

bool MemberList::update(const std::string &id, const std::string &name, const std::string &contact)
{
    MemberNode *n = findNode(id);
    if (n == nullptr)
        return false;
    n->data.name = name;
    n->data.contact = contact;
    return true;
}

void MemberList::clear()
{
    MemberNode *cur = head;
    while (cur != nullptr) {
        MemberNode *next = cur->next;
        delete cur;
        cur = next;
    }
    head = tail = nullptr;
    count = 0;
}
