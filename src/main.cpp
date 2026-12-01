// main.cpp
// ------------------------------------------------------------
//  Book Management System  (Data Structures Project, Dec 2023)
//  Language : C++
//  Concepts : OOP + Data Structures (all made from scratch, no STL)
//
//  Data structures used:
//    - Doubly Linked List  -> stores all books (CRUD)
//    - AVL Tree (balanced BST) -> fast search by book ID
//    - Stack  (template)   -> undo last delete
//    - Circular Queue (template) -> recently viewed books
//    - Max Heap            -> top rated books for recommendations
//    - Bubble Sort         -> sort books by title/author/year/rating
// ------------------------------------------------------------

// We only include Library.cpp here.
// Library.cpp includes all the other class files.
#include "Library.cpp"

int main()
{
    // Creating the object loads books from books.txt
    // (or creates demo books on the first run)
    Library library;

    // Start the main menu loop
    library.run();

    return 0;
}
