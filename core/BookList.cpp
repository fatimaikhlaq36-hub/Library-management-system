#include "BookList.h"

BookList::BookList() : head(nullptr), tail(nullptr), count(0) {}

BookList::~BookList() { clear(); }

bool BookList::insert(const Book &book)
{
    if (findById(book.id) != nullptr)
        return false;                       // duplicate ID

    BookNode *node = new BookNode(book);
    if (head == nullptr) {                  // case 1: empty list
        head = tail = node;
    } else {                                // case 2: link after current tail
        tail->next = node;
        tail = node;
    }
    ++count;
    return true;
}

bool BookList::remove(const std::string &id)
{
    BookNode *prev = nullptr;
    BookNode *cur = head;

    // Walk forward, remembering the previous node because a singly linked
    // node cannot look backwards.
    while (cur != nullptr && cur->data.id != id) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == nullptr)
        return false;                       // not found

    if (prev == nullptr)                    // deleting the head
        head = cur->next;
    else                                    // bypass the node
        prev->next = cur->next;

    if (cur == tail)                        // deleting the tail
        tail = prev;

    delete cur;
    --count;
    return true;
}

Book *BookList::findById(const std::string &id)
{
    for (BookNode *cur = head; cur != nullptr; cur = cur->next)
        if (cur->data.id == id)
            return &cur->data;
    return nullptr;
}

const Book *BookList::findById(const std::string &id) const
{
    for (BookNode *cur = head; cur != nullptr; cur = cur->next)
        if (cur->data.id == id)
            return &cur->data;
    return nullptr;
}

bool BookList::update(const std::string &id, const std::string &title,
                      const std::string &author, int newTotal)
{
    Book *b = findById(id);
    if (b == nullptr)
        return false;

    const int issued = b->totalQuantity - b->availableQuantity;
    if (newTotal < issued)                  // cannot own fewer copies than are out
        return false;

    b->title = title;
    b->author = author;
    b->totalQuantity = newTotal;
    b->availableQuantity = newTotal - issued;
    return true;
}

void BookList::clear()
{
    BookNode *cur = head;
    while (cur != nullptr) {
        BookNode *next = cur->next;
        delete cur;
        cur = next;
    }
    head = tail = nullptr;
    count = 0;
}

int BookList::totalCopies() const
{
    int sum = 0;
    forEach([&sum](const Book &b) { sum += b.totalQuantity; });
    return sum;
}

int BookList::availableCopies() const
{
    int sum = 0;
    forEach([&sum](const Book &b) { sum += b.availableQuantity; });
    return sum;
}
