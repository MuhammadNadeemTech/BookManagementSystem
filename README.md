# 📚 Book Management System (C++ Data Structures)

A console-based application to manage book records, written in **C++**.
Built as a **Data Structures** semester project (December 2023).

It supports full **CRUD** operations, **author filtering**, sorting, undo,
and a **genre-based recommendation system**. All data structures are
**made from scratch** (no STL containers).

---

## ✨ Features

| Feature | Description |
|---|---|
| **Add Book** | Add a new book (title, author, genre, year, rating). Duplicate books are blocked |
| **View Books** | View in list order, or sorted by ID using AVL tree in-order traversal |
| **Search by ID** | Fast search using the AVL tree, O(log n) |
| **Search by Title** | Partial, case-insensitive search (e.g. `"potter"`) |
| **Update Book** | Change title, author, genre, year or rating |
| **Delete Book** | Removes the book from the list and the tree |
| **Undo Delete** | Brings back the last deleted book (uses a Stack) |
| **Filter by Author** | Shows all books by an author (partial match) |
| **Filter by Genre** | Shows all books of a genre |
| **Sort Books** | By title, author, year or rating |
| **Recommendations** | Top-rated books by genre, similar to a book you liked, or based on your recently viewed books |
| **Recently Viewed** | Remembers the last 5 books you opened (uses a Circular Queue) |
| **Statistics** | Total books, average rating, books per genre, tree height and more |
| **File Handling** | Books are saved in `books.txt` and loaded on the next run |

---

## 🧱 Data Structures Used

| Data Structure | File | Used for | Time |
|---|---|---|---|
| **Doubly Linked List** | `BookList.cpp` | Main storage of all books (CRUD) | Add O(1), Delete O(n) |
| **AVL Tree** (self-balancing BST) | `BookAVL.cpp` | Index to search a book by ID | Search / Insert / Delete O(log n) |
| **Stack** (template, linked) | `Stack.cpp` | Undo last delete (LIFO) | Push / Pop O(1) |
| **Circular Queue** (template, array) | `Queue.cpp` | Recently viewed books (FIFO) | Enqueue / Dequeue O(1) |
| **Max Heap** (array) | `MaxHeap.cpp` | Find top-rated books for recommendations | Insert / Extract O(log n) |
| **Bubble Sort** | `BookList.cpp` | Sort books by title, author, year or rating | O(n²) |

### Why an AVL Tree and not a simple BST?
Book IDs are given in increasing order (101, 102, 103 ...). In a simple BST,
every new book goes to the right, so the tree becomes a straight line and
search becomes **O(n)**. The AVL tree balances itself using rotations
(LL, RR, LR, RL), so search stays **O(log n)**.
For example, with 17 books, a simple BST had height **17**, but the AVL tree has height **5**.

### How the Recommendation System Works
1. Go through the linked list and find all books of the chosen genre.
2. Insert them into a **Max Heap** (sorted by rating).
3. Take out the top 5. These are the highest-rated books in that genre.

There are three ways to get recommendations:
- **By genre:** you type a genre.
- **Similar to a book you liked:** same genre as that book, without that book itself.
- **From your history:** the genre you viewed most in your recently viewed queue, without books you already saw.

---

## 🧠 OOP Concepts Used

- **Classes and Objects:** `Book`, `BookList`, `BookAVL`, `MaxHeap`, `Library`
- **Encapsulation:** private data with getters and setters
- **Composition:** `Library` has a `BookList`, `BookAVL`, `Stack` and `Queue`
- **Templates:** `Stack<T>` and `Queue<T>` work with any data type
- **Dynamic Memory:** `new` / `delete`, destructors to free memory
- **Static Members:** `Book::displayHeader()`

---

## 📁 Project Structure

```
BookManagementSystem/
├── src/
│   ├── main.cpp          # program starts here
│   ├── Library.cpp       # menus, recommendations, file handling
│   ├── Book.cpp          # Book class
│   ├── BookList.cpp      # doubly linked list
│   ├── BookAVL.cpp       # AVL tree
│   ├── Stack.cpp         # template stack
│   ├── Queue.cpp         # template circular queue
│   ├── MaxHeap.cpp       # max heap
│   └── Utils.cpp         # input and string helper functions
├── .gitignore
├── LICENSE
└── README.md
```

Each class is in its own `.cpp` file. `main.cpp` includes `Library.cpp`, and
`Library.cpp` includes the other files. Every file has an include guard,
so no file is added twice.

---

## ▶️ How to Run

> **Note:** Compile only `main.cpp`. It already includes all other files.

### Using g++ (Windows / Linux / Mac)
```bash
g++ src/main.cpp -o book
./book          # on Windows: book.exe
```

### Using Dev-C++
Open `src/main.cpp` and press **F11** (Compile & Run).

### Using Visual Studio
Add only `main.cpp` to **Source Files** (keep other files in the same folder).
If you added all files, right-click each other `.cpp` file →
**Properties** → **Excluded From Build** = **Yes**.

On the first run, 17 sample books are added automatically.
Delete `books.txt` to start fresh.

> The undo stack and recently viewed list are kept only while the program
> is running. They are not saved to the file.

---

## 🖥️ Sample Output

**View all books**
```
ID    Title                       Author              Genre            Year  Rating
---------------------------------------------------------------------------------
101   Clean Code                  Robert C. Martin    Programming      2008  4.7
102   The Pragmatic Programmer    Andrew Hunt         Programming      1999  4.8
105   Harry Potter and the Ph...  J.K. Rowling        Fantasy          1997  4.6
110   1984                        George Orwell       Fiction          1949  4.6
114   Dune                        Frank Herbert       Science Fiction  1965  4.5
...
```

**Recommendation: "Because you liked Clean Code"**
```
Top recommended Programming books:

No.  ID    Title                       Author              Genre            Year  Rating
---------------------------------------------------------------------------------
1    102   The Pragmatic Programmer    Andrew Hunt         Programming      1999  4.8
2    103   Introduction to Algorithms  Thomas H. Cormen    Programming      1990  4.5
3    104   Code Complete               Steve McConnell     Programming      1993  4.4
```

**Filter by author: "orwell"**
```
ID    Title                       Author              Genre            Year  Rating
---------------------------------------------------------------------------------
110   1984                        George Orwell       Fiction          1949  4.6
111   Animal Farm                 George Orwell       Fiction          1945  4.3

2 book(s) found.
```

---

## 🛠️ Technologies

- **Language:** C++ (C++11)
- **Concepts:** Data Structures, Object Oriented Programming, File Handling
- **Tools:** g++ / Dev-C++ / Visual Studio

---

## 📄 License

This project is licensed under the MIT License. See [LICENSE](LICENSE) for details.
