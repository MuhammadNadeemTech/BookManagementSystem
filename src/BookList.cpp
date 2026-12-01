// BookList.cpp
// DATA STRUCTURE: Doubly Linked List
//
// This is the MAIN storage of all books.
// Each node has a pointer to the next node AND the previous node.
//
//   NULL <- [Book 1] <-> [Book 2] <-> [Book 3] -> NULL
//            head                      tail
//
// The list OWNS the books, so its destructor deletes them.

// Include guard: makes sure this file is added only ONE time,
// even if many other files include it.
#ifndef BOOK_LIST_CPP
#define BOOK_LIST_CPP

#include <iostream>
#include "Book.cpp"
#include "Utils.cpp"
using namespace std;

// One node of the linked list
class ListNode
{
public:
    Book* data;
    ListNode* next;
    ListNode* prev;

    ListNode(Book* book)
    {
        data = book;
        next = NULL;
        prev = NULL;
    }
};

class BookList
{
private:
    ListNode* head;
    ListNode* tail;
    int count;

    // used by sort(): returns true if book a should come AFTER book b
    bool shouldSwap(Book* a, Book* b, int sortType) const;

public:
    BookList();
    ~BookList();

    void addToEnd(Book* book);         // O(1) because we keep a tail pointer
    Book* removeById(int id);          // unlink node, return the book (not deleted)
    bool exists(string title, string author) const;

    void displayAll() const;
    int searchByTitle(string key) const;     // partial match
    int filterByAuthor(string key) const;    // partial match
    int filterByGenre(string genre) const;   // exact match (ignore case)
    void sort(int sortType);                 // bubble sort

    int getCount() const;
    bool isEmpty() const;
    ListNode* getHead() const;
};

// ---------------- Function definitions ----------------

BookList::BookList()
{
    head = NULL;
    tail = NULL;
    count = 0;
}

// Delete every node AND every book
BookList::~BookList()
{
    ListNode* current = head;
    while (current != NULL)
    {
        ListNode* nextNode = current->next;
        delete current->data;
        delete current;
        current = nextNode;
    }
    head = tail = NULL;
    count = 0;
}

void BookList::addToEnd(Book* book)
{
    ListNode* newNode = new ListNode(book);

    if (head == NULL)          // list is empty
    {
        head = tail = newNode;
    }
    else                       // join new node after tail
    {
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }
    count++;
}

// Remove the node from the list but DO NOT delete the book.
// The book is returned so it can be pushed on the undo stack.
Book* BookList::removeById(int id)
{
    ListNode* current = head;
    while (current != NULL && current->data->getId() != id)
        current = current->next;

    if (current == NULL)       // not found
        return NULL;

    // fix the links around the node
    if (current->prev != NULL)
        current->prev->next = current->next;
    else
        head = current->next;            // removing the first node

    if (current->next != NULL)
        current->next->prev = current->prev;
    else
        tail = current->prev;            // removing the last node

    Book* book = current->data;
    delete current;                      // delete only the node
    count--;
    return book;
}

// Check for duplicate book (same title and same author)
bool BookList::exists(string title, string author) const
{
    for (ListNode* cur = head; cur != NULL; cur = cur->next)
    {
        if (equalsIgnoreCase(cur->data->getTitle(), title) &&
            equalsIgnoreCase(cur->data->getAuthor(), author))
            return true;
    }
    return false;
}

void BookList::displayAll() const
{
    if (head == NULL)
    {
        cout << "No books in the library.\n";
        return;
    }
    Book::displayHeader();
    for (ListNode* cur = head; cur != NULL; cur = cur->next)
        cur->data->displayRow();
    cout << "\nTotal books: " << count << endl;
}

// Linear search, O(n). Returns how many books matched.
int BookList::searchByTitle(string key) const
{
    int found = 0;
    for (ListNode* cur = head; cur != NULL; cur = cur->next)
    {
        if (containsIgnoreCase(cur->data->getTitle(), key))
        {
            if (found == 0)
                Book::displayHeader();
            cur->data->displayRow();
            found++;
        }
    }
    return found;
}

int BookList::filterByAuthor(string key) const
{
    int found = 0;
    for (ListNode* cur = head; cur != NULL; cur = cur->next)
    {
        if (containsIgnoreCase(cur->data->getAuthor(), key))
        {
            if (found == 0)
                Book::displayHeader();
            cur->data->displayRow();
            found++;
        }
    }
    return found;
}

int BookList::filterByGenre(string genre) const
{
    int found = 0;
    for (ListNode* cur = head; cur != NULL; cur = cur->next)
    {
        if (equalsIgnoreCase(cur->data->getGenre(), genre))
        {
            if (found == 0)
                Book::displayHeader();
            cur->data->displayRow();
            found++;
        }
    }
    return found;
}

// sortType: 1 = Title A-Z, 2 = Author A-Z, 3 = Year newest first, 4 = Rating highest first
bool BookList::shouldSwap(Book* a, Book* b, int sortType) const
{
    if (sortType == 1)
        return toLowerCase(a->getTitle()) > toLowerCase(b->getTitle());
    if (sortType == 2)
        return toLowerCase(a->getAuthor()) > toLowerCase(b->getAuthor());
    if (sortType == 3)
        return a->getYear() < b->getYear();
    return a->getRating() < b->getRating();
}

// Bubble sort on a linked list.
// We swap only the Book POINTERS inside the nodes (not the nodes themselves).
// This is safe because the AVL tree also points to the same Book objects.
void BookList::sort(int sortType)
{
    if (count < 2)
        return;

    bool swapped = true;
    while (swapped)
    {
        swapped = false;
        for (ListNode* cur = head; cur->next != NULL; cur = cur->next)
        {
            if (shouldSwap(cur->data, cur->next->data, sortType))
            {
                Book* temp = cur->data;
                cur->data = cur->next->data;
                cur->next->data = temp;
                swapped = true;
            }
        }
    }
}

int BookList::getCount() const { return count; }
bool BookList::isEmpty() const { return count == 0; }
ListNode* BookList::getHead() const { return head; }

#endif
