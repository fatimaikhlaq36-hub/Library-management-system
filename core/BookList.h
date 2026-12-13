#ifndef BOOKLIST_H
#define BOOKLIST_H

#include "Records.h"

// ===========================================================================
//  SINGLY LINKED LIST  -  Book records
//
//      head
//       |
//       v
//    [B001|next] -> [B002|next] -> [B003|next] -> nullptr
//
//  Each node knows only the node after it, so every operation starts at the
//  head and walks forward.  A tail pointer is kept so insertion at the end is
//  O(1) and books appear in the order they were added.
// ===========================================================================

struct BookNode {
    Book data;
    BookNode *next;
    explicit BookNode(const Book &b) : data(b), next(nullptr) {}
};

class BookList {
public:
    BookList();
    ~BookList();

    // Linked lists own raw pointers, so copying is disabled to avoid
    // two lists deleting the same nodes.
    BookList(const BookList &) = delete;
    BookList &operator=(const BookList &) = delete;

    bool insert(const Book &book);                 // append at tail, rejects duplicate ID
    bool remove(const std::string &id);            // unlink + delete node
    Book *findById(const std::string &id);         // nullptr when not found
    const Book *findById(const std::string &id) const;
    bool update(const std::string &id, const std::string &title,
                const std::string &author, int newTotal);
    void clear();

    bool isEmpty() const { return head == nullptr; }
    int size() const { return count; }
    const BookNode *first() const { return head; }

    // Traversal from head to tail: visit(const Book&) is called for each node.
    template <typename Visitor>
    void forEach(Visitor visit) const {
        for (BookNode *cur = head; cur != nullptr; cur = cur->next)
            visit(cur->data);
    }

    int totalCopies() const;
    int availableCopies() const;

private:
    BookNode *head;
    BookNode *tail;
    int count;
};

#endif // BOOKLIST_H
