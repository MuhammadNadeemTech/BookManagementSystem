// Library.cpp
// The Library class connects all the data structures together:
//
//   BookList  (doubly linked list) -> main storage of books
//   BookAVL   (AVL tree)           -> fast search by ID (always balanced)
//   Stack     (template)           -> undo last delete
//   Queue     (template, circular) -> recently viewed books
//   MaxHeap                        -> top rated books for recommendations
//
// It also has all the menus and saves / loads books using file handling.

// Include guard: makes sure this file is added only ONE time,
// even if many other files include it.
#ifndef LIBRARY_CPP
#define LIBRARY_CPP

#include <iostream>
#include <iomanip>
#include <fstream>
#include "BookList.cpp"
#include "BookAVL.cpp"
#include "Stack.cpp"
#include "Queue.cpp"
#include "MaxHeap.cpp"
#include "Utils.cpp"
using namespace std;

const string DATA_FILE = "books.txt";
const int RECENT_LIMIT = 5;        // how many recently viewed books we remember
const int TOP_RECOMMENDATIONS = 5; // how many books we recommend
const int MAX_GENRES = 50;

class Library
{
private:
    BookList books;                 // composition: Library HAS-A list
    BookAVL index;                  // composition: Library HAS-A AVL tree
    Stack<Book*> deletedBooks;      // for undo
    Queue<int> recentlyViewed;      // stores book IDs
    int nextId;

    // ----- CRUD -----
    void addBook();
    void viewAllBooks();
    void searchById();
    void searchByTitle();
    void updateBook();
    void deleteBook();
    void undoDelete();

    // ----- filters and sorting -----
    void filterByAuthor();
    void filterByGenre();
    void sortBooks();

    // ----- recommendation system -----
    void recommendationMenu();
    void recommend(string genre, int excludeId, bool skipViewed);
    void recommendFromRecent();
    void showRecentlyViewed();
    void addToRecent(int id);
    bool isRecentlyViewed(int id) const;
    int getAllGenres(string genres[]) const;
    void showGenres() const;

    // ----- other -----
    void showStatistics() const;
    void viewBook(Book* book);
    void addBookToStructures(Book* book);

    // ----- file handling -----
    void saveData() const;
    bool loadData();
    void loadDemoData();

public:
    Library();
    ~Library();
    void run();
};

// ---------------- Function definitions ----------------

// "recentlyViewed(RECENT_LIMIT)" calls the Queue constructor
// (member initializer list)
Library::Library() : recentlyViewed(RECENT_LIMIT)
{
    nextId = 101;   // first book ID

    if (!loadData())
    {
        loadDemoData();
        saveData();
    }
}

// BookList deletes its own books. But books on the undo stack are
// no longer in the list, so we must delete them here.
Library::~Library()
{
    Book* book;
    while (deletedBooks.pop(book))
        delete book;
}

// Every new book must go in BOTH the list and the AVL tree
void Library::addBookToStructures(Book* book)
{
    books.addToEnd(book);
    index.insert(book);
}

// =====================================================================
//                              MAIN MENU
// =====================================================================

void Library::run()
{
    while (true)
    {
        cout << "\n";
        printLine();
        cout << "                     BOOK MANAGEMENT SYSTEM\n";
        printLine();
        cout << " 1. Add New Book\n";
        cout << " 2. View All Books\n";
        cout << " 3. Search Book by ID\n";
        cout << " 4. Search Book by Title\n";
        cout << " 5. Update Book\n";
        cout << " 6. Delete Book\n";
        cout << " 7. Undo Last Delete\n";
        cout << " 8. Filter Books by Author\n";
        cout << " 9. Filter Books by Genre\n";
        cout << "10. Sort Books\n";
        cout << "11. Get Book Recommendations\n";
        cout << "12. Recently Viewed Books\n";
        cout << "13. Library Statistics\n";
        cout << " 0. Save and Exit\n";

        int choice = readInt("Enter your choice: ", 0, 13);

        switch (choice)
        {
        case 1:  addBook(); break;
        case 2:  viewAllBooks(); break;
        case 3:  searchById(); break;
        case 4:  searchByTitle(); break;
        case 5:  updateBook(); break;
        case 6:  deleteBook(); break;
        case 7:  undoDelete(); break;
        case 8:  filterByAuthor(); break;
        case 9:  filterByGenre(); break;
        case 10: sortBooks(); break;
        case 11: recommendationMenu(); continue;   // it has its own pause
        case 12: showRecentlyViewed(); break;
        case 13: showStatistics(); break;
        case 0:
            saveData();
            cout << "Data saved to " << DATA_FILE << ". Goodbye!\n";
            return;
        }
        pressEnter();
    }
}

// =====================================================================
//                         CRUD OPERATIONS
//   C = Create (add), R = Read (view/search), U = Update, D = Delete
// =====================================================================

// ---------- CREATE ----------
void Library::addBook()
{
    cout << "\n--- Add New Book ---\n";
    string title = readText("Title  : ");
    string author = readText("Author : ");

    if (books.exists(title, author))
    {
        cout << "This book is already in the library.\n";
        return;
    }

    showGenres();
    string genre = readText("Genre  : ");
    int year = readInt("Year   : ", 1000, 2023);
    double rating = readDouble("Rating (0 - 5): ", 0, 5);

    Book* book = new Book(nextId, title, author, genre, year, rating);
    addBookToStructures(book);
    nextId++;

    cout << "\nBook added successfully! Book ID: " << book->getId() << endl;
    saveData();
}

// ---------- READ ----------
void Library::viewAllBooks()
{
    cout << "\nView books in:\n";
    cout << "1. Current list order (Linked List)\n";
    cout << "2. ID order (AVL Tree In-order Traversal)\n";
    int choice = readInt("Enter choice: ", 1, 2);

    cout << endl;
    if (choice == 1)
        books.displayAll();
    else
    {
        index.displayInOrder();
        cout << "\nTotal books: " << index.getCount() << endl;
    }
}

// Shows full details and saves the book in "recently viewed"
void Library::viewBook(Book* book)
{
    book->displayDetails();
    addToRecent(book->getId());
}

// Uses AVL tree -> O(log n)
void Library::searchById()
{
    int id = readInt("Enter Book ID: ", 1, 999999);
    Book* book = index.search(id);

    if (book == NULL)
        cout << "No book found with ID " << id << ".\n";
    else
        viewBook(book);
}

// Uses linked list -> O(n), but allows partial match
void Library::searchByTitle()
{
    string key = readText("Enter title (or part of title): ");
    cout << endl;
    int found = books.searchByTitle(key);

    if (found == 0)
    {
        cout << "No book found with \"" << key << "\" in the title.\n";
        return;
    }

    cout << "\n" << found << " book(s) found.\n";
    int id = readInt("Enter ID to see details (0 to skip): ", 0, 999999);
    if (id != 0)
    {
        Book* book = index.search(id);
        if (book != NULL)
            viewBook(book);
        else
            cout << "Invalid ID.\n";
    }
}

// ---------- UPDATE ----------
void Library::updateBook()
{
    int id = readInt("Enter ID of book to update: ", 1, 999999);
    Book* book = index.search(id);
    if (book == NULL)
    {
        cout << "No book found with ID " << id << ".\n";
        return;
    }

    while (true)
    {
        book->displayDetails();
        cout << "\nWhat do you want to update?\n";
        cout << "1. Title\n2. Author\n3. Genre\n4. Year\n5. Rating\n0. Done\n";
        int choice = readInt("Enter choice: ", 0, 5);

        if (choice == 0)
            break;
        else if (choice == 1)
            book->setTitle(readText("New title: "));
        else if (choice == 2)
            book->setAuthor(readText("New author: "));
        else if (choice == 3)
            book->setGenre(readText("New genre: "));
        else if (choice == 4)
            book->setYear(readInt("New year: ", 1000, 2023));
        else if (choice == 5)
            book->setRating(readDouble("New rating (0 - 5): ", 0, 5));

        cout << "Updated!\n";
    }
    // Note: ID never changes, so the AVL tree does not need any change.
    saveData();
}

// ---------- DELETE ----------
void Library::deleteBook()
{
    int id = readInt("Enter ID of book to delete: ", 1, 999999);
    Book* book = index.search(id);
    if (book == NULL)
    {
        cout << "No book found with ID " << id << ".\n";
        return;
    }

    book->displayDetails();
    int confirm = readInt("Delete this book? (1 = Yes, 0 = No): ", 0, 1);
    if (confirm == 0)
    {
        cout << "Cancelled.\n";
        return;
    }

    index.remove(id);                // remove from AVL tree
    books.removeById(id);            // remove from linked list
    deletedBooks.push(book);         // keep it on stack for undo

    cout << "Book deleted. (You can use 'Undo Last Delete' to bring it back.)\n";
    saveData();
}

// Pop the last deleted book from the stack and put it back
void Library::undoDelete()
{
    Book* book;
    if (!deletedBooks.pop(book))
    {
        cout << "Nothing to undo.\n";
        return;
    }

    addBookToStructures(book);
    cout << "Restored: \"" << book->getTitle() << "\" (ID " << book->getId() << ")\n";
    cout << "Books left in undo stack: " << deletedBooks.size() << endl;
    saveData();
}

// =====================================================================
//                        FILTERS AND SORTING
// =====================================================================

void Library::filterByAuthor()
{
    string author = readText("Enter author name (or part of it): ");
    cout << endl;
    int found = books.filterByAuthor(author);

    if (found == 0)
        cout << "No books found by \"" << author << "\".\n";
    else
        cout << "\n" << found << " book(s) found.\n";
}

void Library::filterByGenre()
{
    showGenres();
    string genre = readText("Enter genre: ");
    cout << endl;
    int found = books.filterByGenre(genre);

    if (found == 0)
        cout << "No books found in genre \"" << genre << "\".\n";
    else
        cout << "\n" << found << " book(s) found.\n";
}

void Library::sortBooks()
{
    cout << "\nSort books by:\n";
    cout << "1. Title (A - Z)\n";
    cout << "2. Author (A - Z)\n";
    cout << "3. Year (newest first)\n";
    cout << "4. Rating (highest first)\n";
    int choice = readInt("Enter choice: ", 1, 4);

    books.sort(choice);
    cout << "\nBooks sorted:\n\n";
    books.displayAll();
    saveData();   // the new order is saved
}

// =====================================================================
//                     GENRE-BASED RECOMMENDATION SYSTEM
// Idea: find all books of a genre, put them in a Max Heap by rating,
// then take out the top 5. So the user gets the BEST books of that genre.
// =====================================================================

void Library::recommendationMenu()
{
    cout << "\n--- Book Recommendations ---\n";
    cout << "1. Recommend by Genre\n";
    cout << "2. Recommend books similar to a book I liked\n";
    cout << "3. Recommend based on my recently viewed books\n";
    cout << "0. Back\n";
    int choice = readInt("Enter choice: ", 0, 3);

    if (choice == 0)
        return;

    if (choice == 1)
    {
        showGenres();
        string genre = readText("Enter genre: ");
        recommend(genre, -1, false);
    }
    else if (choice == 2)
    {
        int id = readInt("Enter ID of the book you liked: ", 1, 999999);
        Book* liked = index.search(id);
        if (liked == NULL)
            cout << "No book found with ID " << id << ".\n";
        else
        {
            cout << "Because you liked \"" << liked->getTitle() << "\" ("
                 << liked->getGenre() << "):\n";
            recommend(liked->getGenre(), liked->getId(), false);
        }
    }
    else
    {
        recommendFromRecent();
    }
    pressEnter();
}

// genre      : which genre to recommend
// excludeId  : do not recommend this book (-1 means none)
// skipViewed : if true, do not recommend books the user already viewed
void Library::recommend(string genre, int excludeId, bool skipViewed)
{
    MaxHeap heap(books.getCount());

    // Step 1: put all matching books in the heap
    for (ListNode* cur = books.getHead(); cur != NULL; cur = cur->next)
    {
        Book* b = cur->data;
        if (!equalsIgnoreCase(b->getGenre(), genre))
            continue;
        if (b->getId() == excludeId)
            continue;
        if (skipViewed && isRecentlyViewed(b->getId()))
            continue;
        heap.insert(b);
    }

    if (heap.isEmpty())
    {
        cout << "\nSorry, no recommendations found for genre \"" << genre << "\".\n";
        return;
    }

    // Step 2: take the highest rated books out of the heap
    // (we print the genre name as it is saved in the book, e.g. "Fantasy")
    cout << "\nTop recommended " << heap.peekMax()->getGenre() << " books:\n\n";
    cout << left << setw(5) << "No.";
    Book::displayHeader();

    int rank = 1;
    while (!heap.isEmpty() && rank <= TOP_RECOMMENDATIONS)
    {
        Book* b = heap.extractMax();
        cout << left << setw(5) << rank;
        b->displayRow();
        rank++;
    }
}

// Find the genre the user viewed the MOST, then recommend from it
void Library::recommendFromRecent()
{
    if (recentlyViewed.isEmpty())
    {
        cout << "You have not viewed any book yet.\n";
        cout << "Search a book by ID or title first, then try again.\n";
        return;
    }

    // count how many times each genre appears in recently viewed
    string genres[RECENT_LIMIT];
    int counts[RECENT_LIMIT];
    int total = 0;

    for (int i = 0; i < recentlyViewed.size(); i++)
    {
        Book* b = index.search(recentlyViewed.getAt(i));
        if (b == NULL)
            continue;   // book was deleted

        bool found = false;
        for (int j = 0; j < total; j++)
        {
            if (equalsIgnoreCase(genres[j], b->getGenre()))
            {
                counts[j]++;
                found = true;
                break;
            }
        }
        if (!found)
        {
            genres[total] = b->getGenre();
            counts[total] = 1;
            total++;
        }
    }

    if (total == 0)
    {
        cout << "Your recently viewed books were deleted. Nothing to recommend.\n";
        return;
    }

    // find the genre with the highest count
    int best = 0;
    for (int i = 1; i < total; i++)
        if (counts[i] > counts[best])
            best = i;

    cout << "\nYou mostly viewed " << genres[best] << " books ("
         << counts[best] << " of your last " << recentlyViewed.size() << ").\n";
    recommend(genres[best], -1, true);
}

// =====================================================================
//                         RECENTLY VIEWED (QUEUE)
// =====================================================================

void Library::addToRecent(int id)
{
    // if the same book was viewed last time, do not add it again
    if (!recentlyViewed.isEmpty() &&
        recentlyViewed.getAt(recentlyViewed.size() - 1) == id)
        return;

    // queue is full -> remove the oldest one first (FIFO)
    if (recentlyViewed.isFull())
    {
        int removed;
        recentlyViewed.dequeue(removed);
    }
    recentlyViewed.enqueue(id);
}

bool Library::isRecentlyViewed(int id) const
{
    for (int i = 0; i < recentlyViewed.size(); i++)
        if (recentlyViewed.getAt(i) == id)
            return true;
    return false;
}

void Library::showRecentlyViewed()
{
    cout << "\n--- Recently Viewed Books (oldest to newest) ---\n\n";
    if (recentlyViewed.isEmpty())
    {
        cout << "No books viewed yet in this session.\n";
        return;
    }

    Book::displayHeader();
    for (int i = 0; i < recentlyViewed.size(); i++)
    {
        int id = recentlyViewed.getAt(i);
        Book* b = index.search(id);
        if (b != NULL)
            b->displayRow();
        else
            cout << left << setw(6) << id << "(this book was deleted)\n";
    }
}

// =====================================================================
//                              GENRES
// =====================================================================

// Fill the array with all different genres. Returns how many.
int Library::getAllGenres(string genres[]) const
{
    int total = 0;
    for (ListNode* cur = books.getHead(); cur != NULL; cur = cur->next)
    {
        string g = cur->data->getGenre();
        bool already = false;
        for (int i = 0; i < total; i++)
        {
            if (equalsIgnoreCase(genres[i], g))
            {
                already = true;
                break;
            }
        }
        if (!already && total < MAX_GENRES)
        {
            genres[total] = g;
            total++;
        }
    }
    return total;
}

void Library::showGenres() const
{
    string genres[MAX_GENRES];
    int total = getAllGenres(genres);
    if (total == 0)
        return;

    cout << "Available genres: ";
    for (int i = 0; i < total; i++)
    {
        cout << genres[i];
        if (i < total - 1)
            cout << ", ";
    }
    cout << endl;
}

// =====================================================================
//                            STATISTICS
// =====================================================================

void Library::showStatistics() const
{
    cout << "\n--- Library Statistics ---\n";
    cout << "Total books         : " << books.getCount() << endl;

    if (books.isEmpty())
        return;

    double sum = 0;
    Book* best = books.getHead()->data;
    Book* oldest = books.getHead()->data;

    for (ListNode* cur = books.getHead(); cur != NULL; cur = cur->next)
    {
        Book* b = cur->data;
        sum += b->getRating();
        if (b->getRating() > best->getRating())
            best = b;
        if (b->getYear() < oldest->getYear())
            oldest = b;
    }

    string genres[MAX_GENRES];
    int totalGenres = getAllGenres(genres);

    cout << fixed << setprecision(2);
    cout << "Total genres        : " << totalGenres << endl;
    cout << "Average rating      : " << sum / books.getCount() << endl;
    cout << "Highest rated book  : " << best->getTitle() << " (" << setprecision(1) << best->getRating() << ")\n";
    cout << "Oldest book         : " << oldest->getTitle() << " (" << oldest->getYear() << ")\n";
    cout << "AVL tree height     : " << index.getHeight() << endl;
    cout << "Books in undo stack : " << deletedBooks.size() << endl;

    cout << "\nBooks per genre:\n";
    for (int i = 0; i < totalGenres; i++)
    {
        int count = 0;
        for (ListNode* cur = books.getHead(); cur != NULL; cur = cur->next)
            if (equalsIgnoreCase(cur->data->getGenre(), genres[i]))
                count++;
        cout << "  " << left << setw(18) << genres[i] << count << endl;
    }
}

// =====================================================================
//                           FILE HANDLING
// File format (every value on its own line, so spaces in names work):
//   nextId
//   number of books
//   then for each book: id, title, author, genre, year, rating
// =====================================================================

void Library::saveData() const
{
    ofstream out(DATA_FILE.c_str());
    if (!out)
    {
        cout << "Error: could not save data!\n";
        return;
    }

    out << nextId << "\n" << books.getCount() << "\n";
    for (ListNode* cur = books.getHead(); cur != NULL; cur = cur->next)
    {
        Book* b = cur->data;
        out << b->getId() << "\n"
            << b->getTitle() << "\n"
            << b->getAuthor() << "\n"
            << b->getGenre() << "\n"
            << b->getYear() << "\n"
            << b->getRating() << "\n";
    }
    out.close();
}

bool Library::loadData()
{
    ifstream in(DATA_FILE.c_str());
    if (!in)
        return false;   // file does not exist (first run)

    try
    {
        string line;
        getline(in, line);
        nextId = stoi(line);

        getline(in, line);
        int total = stoi(line);

        for (int i = 0; i < total; i++)
        {
            string id, title, author, genre, year, rating;
            getline(in, id);
            getline(in, title);
            getline(in, author);
            getline(in, genre);
            getline(in, year);
            getline(in, rating);

            Book* book = new Book(stoi(id), title, author, genre, stoi(year), stod(rating));
            addBookToStructures(book);
        }
    }
    catch (...)
    {
        // if the file is broken, we stop and use what was loaded
        cout << "Warning: " << DATA_FILE << " is damaged. Some books may be missing.\n";
    }

    in.close();
    return true;
}

// Sample books, created only the very first time the program runs.
// Ratings are sample values for testing.
void Library::loadDemoData()
{
    addBookToStructures(new Book(nextId++, "Clean Code", "Robert C. Martin", "Programming", 2008, 4.7));
    addBookToStructures(new Book(nextId++, "The Pragmatic Programmer", "Andrew Hunt", "Programming", 1999, 4.8));
    addBookToStructures(new Book(nextId++, "Introduction to Algorithms", "Thomas H. Cormen", "Programming", 1990, 4.5));
    addBookToStructures(new Book(nextId++, "Code Complete", "Steve McConnell", "Programming", 1993, 4.4));
    addBookToStructures(new Book(nextId++, "Harry Potter and the Philosopher's Stone", "J.K. Rowling", "Fantasy", 1997, 4.6));
    addBookToStructures(new Book(nextId++, "Harry Potter and the Chamber of Secrets", "J.K. Rowling", "Fantasy", 1998, 4.4));
    addBookToStructures(new Book(nextId++, "The Hobbit", "J.R.R. Tolkien", "Fantasy", 1937, 4.7));
    addBookToStructures(new Book(nextId++, "The Alchemist", "Paulo Coelho", "Fiction", 1988, 4.2));
    addBookToStructures(new Book(nextId++, "To Kill a Mockingbird", "Harper Lee", "Fiction", 1960, 4.8));
    addBookToStructures(new Book(nextId++, "1984", "George Orwell", "Fiction", 1949, 4.6));
    addBookToStructures(new Book(nextId++, "Animal Farm", "George Orwell", "Fiction", 1945, 4.3));
    addBookToStructures(new Book(nextId++, "Atomic Habits", "James Clear", "Self Help", 2018, 4.8));
    addBookToStructures(new Book(nextId++, "Rich Dad Poor Dad", "Robert Kiyosaki", "Self Help", 1997, 4.1));
    addBookToStructures(new Book(nextId++, "Dune", "Frank Herbert", "Science Fiction", 1965, 4.5));
    addBookToStructures(new Book(nextId++, "Foundation", "Isaac Asimov", "Science Fiction", 1951, 4.3));
    addBookToStructures(new Book(nextId++, "The Murder of Roger Ackroyd", "Agatha Christie", "Mystery", 1926, 4.4));
    addBookToStructures(new Book(nextId++, "Sherlock Holmes: A Study in Scarlet", "Arthur Conan Doyle", "Mystery", 1887, 4.2));
}

#endif
