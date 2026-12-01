// Stack.cpp
// DATA STRUCTURE: Stack (LIFO = Last In, First Out)
// Made with a linked list and a TEMPLATE, so it can store any data type.
//
// Used for "Undo Delete": every deleted book is pushed on the stack.
// Undo pops the LAST deleted book and puts it back.
//
//   top -> [Book C] -> [Book B] -> [Book A] -> NULL

// Include guard: makes sure this file is added only ONE time,
// even if many other files include it.
#ifndef STACK_CPP
#define STACK_CPP

#include <iostream>
using namespace std;

template <class T>
class Stack
{
private:
    // one node of the stack
    struct Node
    {
        T data;
        Node* next;
    };

    Node* top;
    int count;

public:
    Stack()
    {
        top = NULL;
        count = 0;
    }

    // Deletes only the nodes. If T is a pointer, the owner must
    // delete the objects before (see Library destructor).
    ~Stack()
    {
        while (top != NULL)
        {
            Node* temp = top;
            top = top->next;
            delete temp;
        }
    }

    // add on top - O(1)
    void push(T value)
    {
        Node* newNode = new Node;
        newNode->data = value;
        newNode->next = top;
        top = newNode;
        count++;
    }

    // remove from top - O(1). Returns false if stack is empty.
    bool pop(T& value)
    {
        if (isEmpty())
            return false;
        Node* temp = top;
        value = top->data;
        top = top->next;
        delete temp;
        count--;
        return true;
    }

    // see the top value without removing it
    bool peek(T& value) const
    {
        if (isEmpty())
            return false;
        value = top->data;
        return true;
    }

    bool isEmpty() const { return top == NULL; }
    int size() const { return count; }
};

#endif
