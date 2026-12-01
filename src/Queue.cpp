// Queue.cpp
// DATA STRUCTURE: Circular Queue (FIFO = First In, First Out)
// Made with an array and a TEMPLATE, so it can store any data type.
//
// Used for "Recently Viewed Books" (keeps the last 5 book IDs).
// When the queue is full, the OLDEST item is removed first.
//
// Circular means when "rear" reaches the end of the array,
// it goes back to index 0:   rear = (rear + 1) % capacity

// Include guard: makes sure this file is added only ONE time,
// even if many other files include it.
#ifndef QUEUE_CPP
#define QUEUE_CPP

#include <iostream>
using namespace std;

template <class T>
class Queue
{
private:
    T* arr;
    int front;      // index of first item
    int rear;       // index of last item
    int count;      // number of items
    int capacity;   // max items

public:
    Queue(int capacity)
    {
        this->capacity = capacity;
        arr = new T[capacity];
        front = 0;
        rear = -1;
        count = 0;
    }

    ~Queue()
    {
        delete[] arr;
    }

    bool isEmpty() const { return count == 0; }
    bool isFull() const { return count == capacity; }
    int size() const { return count; }

    // add at rear - O(1)
    bool enqueue(T value)
    {
        if (isFull())
            return false;
        rear = (rear + 1) % capacity;
        arr[rear] = value;
        count++;
        return true;
    }

    // remove from front - O(1)
    bool dequeue(T& value)
    {
        if (isEmpty())
            return false;
        value = arr[front];
        front = (front + 1) % capacity;
        count--;
        return true;
    }

    // get item at position i (0 = oldest, size-1 = newest)
    T getAt(int i) const
    {
        return arr[(front + i) % capacity];
    }
};

#endif
