// MaxHeap.cpp
// DATA STRUCTURE: Max Heap (array based)
//
// Used by the RECOMMENDATION system.
// The book with the HIGHEST rating is always at the top (index 0).
// So to get the "top 5" books we just remove the max 5 times.
//
// Array index rules:
//   parent of i      = (i - 1) / 2
//   left child of i  = 2 * i + 1
//   right child of i = 2 * i + 2
//
// Insert and extractMax are O(log n).
// The heap does NOT own the books, it only stores pointers.

// Include guard: makes sure this file is added only ONE time,
// even if many other files include it.
#ifndef MAX_HEAP_CPP
#define MAX_HEAP_CPP

#include <iostream>
#include "Book.cpp"
using namespace std;

class MaxHeap
{
private:
    Book** arr;      // dynamic array of Book pointers
    int count;
    int capacity;

    void heapifyUp(int index);
    void heapifyDown(int index);
    void swap(int i, int j);

public:
    MaxHeap(int capacity);
    ~MaxHeap();

    bool insert(Book* book);
    Book* extractMax();
    Book* peekMax() const;     // see the top without removing
    bool isEmpty() const;
    int size() const;
};

// ---------------- Function definitions ----------------

MaxHeap::MaxHeap(int capacity)
{
    if (capacity < 1)
        capacity = 1;
    this->capacity = capacity;
    arr = new Book*[capacity];
    count = 0;
}

MaxHeap::~MaxHeap()
{
    delete[] arr;   // only the array, not the books
}

void MaxHeap::swap(int i, int j)
{
    Book* temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;
}

// Move the new item UP while it is bigger than its parent
void MaxHeap::heapifyUp(int index)
{
    while (index > 0)
    {
        int parent = (index - 1) / 2;
        if (arr[index]->getRating() > arr[parent]->getRating())
        {
            swap(index, parent);
            index = parent;
        }
        else
            break;
    }
}

// Move the top item DOWN while a child is bigger than it
void MaxHeap::heapifyDown(int index)
{
    while (true)
    {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int largest = index;

        if (left < count && arr[left]->getRating() > arr[largest]->getRating())
            largest = left;
        if (right < count && arr[right]->getRating() > arr[largest]->getRating())
            largest = right;

        if (largest == index)
            break;

        swap(index, largest);
        index = largest;
    }
}

bool MaxHeap::insert(Book* book)
{
    if (count == capacity)
        return false;
    arr[count] = book;      // put at the end
    heapifyUp(count);       // then fix the heap
    count++;
    return true;
}

Book* MaxHeap::extractMax()
{
    if (count == 0)
        return NULL;

    Book* top = arr[0];
    arr[0] = arr[count - 1];   // move last item to top
    count--;
    heapifyDown(0);            // then fix the heap
    return top;
}

Book* MaxHeap::peekMax() const
{
    if (count == 0)
        return NULL;
    return arr[0];
}

bool MaxHeap::isEmpty() const { return count == 0; }
int MaxHeap::size() const { return count; }

#endif
