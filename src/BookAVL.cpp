// BookAVL.cpp
// DATA STRUCTURE: AVL Tree (self-balancing Binary Search Tree)
//
// Used as an INDEX to find a book by its ID quickly.
// BST rule: left child ID < parent ID < right child ID
//
// WHY AVL and not a simple BST?
// Book IDs are given in increasing order (101, 102, 103 ...).
// In a simple BST every new book goes to the RIGHT, so the tree becomes
// a straight line (like a linked list) and search becomes O(n).
//
//   Simple BST (bad):  101 -> 102 -> 103 -> 104   (all on the right side)
//
//   AVL Tree (good):          102
//                            /   \   (balanced)
//                         101     103
//                                    \   (104 goes here)
//                                    104
//
// AVL keeps the tree balanced: for every node,
//   balance factor = height(left) - height(right)  must be -1, 0 or 1.
// If it becomes 2 or -2, we fix it with ROTATIONS (LL, RR, LR, RL).
// So search, insert and delete are always O(log n).
//
// The AVL tree does NOT own the books (the linked list does),
// so it only deletes its own nodes.

// Include guard: makes sure this file is added only ONE time,
// even if many other files include it.
#ifndef BOOK_AVL_CPP
#define BOOK_AVL_CPP

#include <iostream>
#include "Book.cpp"
using namespace std;

// One node of the tree
class AVLNode
{
public:
    Book* data;
    AVLNode* left;
    AVLNode* right;
    int height;     // height of this node (a leaf has height 1)

    AVLNode(Book* book)
    {
        data = book;
        left = NULL;
        right = NULL;
        height = 1;
    }
};

class BookAVL
{
private:
    AVLNode* root;
    int count;

    // small helpers
    int height(AVLNode* node) const;
    int balanceFactor(AVLNode* node) const;
    void updateHeight(AVLNode* node);
    int maxOf(int a, int b) const;

    // rotations
    AVLNode* rotateRight(AVLNode* y);
    AVLNode* rotateLeft(AVLNode* x);
    AVLNode* rebalance(AVLNode* node);

    // recursive helper functions (they work on a sub-tree)
    AVLNode* insert(AVLNode* node, Book* book);
    AVLNode* remove(AVLNode* node, int id, bool& removed);
    AVLNode* findMin(AVLNode* node) const;
    void inorder(AVLNode* node) const;
    void destroy(AVLNode* node);

public:
    BookAVL();
    ~BookAVL();

    void insert(Book* book);
    Book* search(int id) const;
    bool remove(int id);
    void displayInOrder() const;   // prints books sorted by ID
    int getHeight() const;
    int getCount() const;
};

// ---------------- Function definitions ----------------

BookAVL::BookAVL()
{
    root = NULL;
    count = 0;
}

BookAVL::~BookAVL()
{
    destroy(root);
}

// Post-order delete: delete children first, then the node
void BookAVL::destroy(AVLNode* node)
{
    if (node == NULL)
        return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

// ---------- HELPERS ----------

int BookAVL::maxOf(int a, int b) const
{
    return (a > b) ? a : b;
}

int BookAVL::height(AVLNode* node) const
{
    if (node == NULL)
        return 0;
    return node->height;
}

int BookAVL::balanceFactor(AVLNode* node) const
{
    if (node == NULL)
        return 0;
    return height(node->left) - height(node->right);
}

void BookAVL::updateHeight(AVLNode* node)
{
    node->height = 1 + maxOf(height(node->left), height(node->right));
}

// ---------- ROTATIONS ----------
//
//  Right rotation (fixes Left-Left case):
//
//          y                x
//         / \              / 
//        x   C    --->    A   y
//       / \                  / 
//      A   B                B   C
//
AVLNode* BookAVL::rotateRight(AVLNode* y)
{
    AVLNode* x = y->left;
    AVLNode* B = x->right;

    x->right = y;
    y->left = B;

    updateHeight(y);   // y is now lower, so update it first
    updateHeight(x);
    return x;          // x is the new root of this sub-tree
}

//  Left rotation (fixes Right-Right case):
//
//        x                    y
//       / \                  / 
//      A   y      --->      x   C
//         / \              / 
//        B   C            A   B
//
AVLNode* BookAVL::rotateLeft(AVLNode* x)
{
    AVLNode* y = x->right;
    AVLNode* B = y->left;

    y->left = x;
    x->right = B;

    updateHeight(x);
    updateHeight(y);
    return y;
}

// Check balance and do the correct rotation (4 cases)
AVLNode* BookAVL::rebalance(AVLNode* node)
{
    updateHeight(node);
    int balance = balanceFactor(node);

    // Left heavy
    if (balance > 1)
    {
        // Left-Right case: first rotate the left child to the left
        if (balanceFactor(node->left) < 0)
            node->left = rotateLeft(node->left);
        // Left-Left case
        return rotateRight(node);
    }

    // Right heavy
    if (balance < -1)
    {
        // Right-Left case: first rotate the right child to the right
        if (balanceFactor(node->right) > 0)
            node->right = rotateRight(node->right);
        // Right-Right case
        return rotateLeft(node);
    }

    return node;   // already balanced
}

// ---------- INSERT ----------
void BookAVL::insert(Book* book)
{
    root = insert(root, book);
}

AVLNode* BookAVL::insert(AVLNode* node, Book* book)
{
    // Step 1: normal BST insert
    if (node == NULL)
    {
        count++;
        return new AVLNode(book);
    }

    if (book->getId() < node->data->getId())
        node->left = insert(node->left, book);
    else if (book->getId() > node->data->getId())
        node->right = insert(node->right, book);
    else
        return node;   // same ID already exists (IDs are unique)

    // Step 2: fix balance on the way back up
    return rebalance(node);
}

// ---------- SEARCH (iterative) ----------
Book* BookAVL::search(int id) const
{
    AVLNode* current = root;
    while (current != NULL)
    {
        if (id == current->data->getId())
            return current->data;
        else if (id < current->data->getId())
            current = current->left;
        else
            current = current->right;
    }
    return NULL;   // not found
}

// ---------- DELETE ----------
bool BookAVL::remove(int id)
{
    bool removed = false;
    root = remove(root, id, removed);
    if (removed)
        count--;
    return removed;
}

AVLNode* BookAVL::findMin(AVLNode* node) const
{
    while (node != NULL && node->left != NULL)
        node = node->left;
    return node;
}

// 3 cases of BST delete:
//   1) node has no child    -> just delete it
//   2) node has one child   -> replace node with its child
//   3) node has two children -> copy inorder successor, then delete successor
// After deleting, we rebalance on the way back up.
AVLNode* BookAVL::remove(AVLNode* node, int id, bool& removed)
{
    if (node == NULL)
        return NULL;

    if (id < node->data->getId())
        node->left = remove(node->left, id, removed);
    else if (id > node->data->getId())
        node->right = remove(node->right, id, removed);
    else
    {
        removed = true;

        // case 1 and case 2
        if (node->left == NULL || node->right == NULL)
        {
            AVLNode* child = (node->left != NULL) ? node->left : node->right;
            delete node;
            return child;   // child is already balanced (or NULL)
        }

        // case 3: smallest node in the right sub-tree
        AVLNode* successor = findMin(node->right);
        node->data = successor->data;
        bool dummy = false;
        node->right = remove(node->right, successor->data->getId(), dummy);
    }

    return rebalance(node);
}

// ---------- TRAVERSAL ----------
// In-order (Left, Root, Right) gives books sorted by ID
void BookAVL::inorder(AVLNode* node) const
{
    if (node == NULL)
        return;
    inorder(node->left);
    node->data->displayRow();
    inorder(node->right);
}

void BookAVL::displayInOrder() const
{
    if (root == NULL)
    {
        cout << "No books in the library.\n";
        return;
    }
    Book::displayHeader();
    inorder(root);
}

int BookAVL::getHeight() const { return height(root); }
int BookAVL::getCount() const { return count; }

#endif
