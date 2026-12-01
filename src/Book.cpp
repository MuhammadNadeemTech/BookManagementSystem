// Book.cpp
// The Book class stores the data of ONE book.
// Every data structure in this project (linked list, AVL tree, heap, stack)
// stores pointers to Book objects.

// Include guard: makes sure this file is added only ONE time,
// even if many other files include it.
#ifndef BOOK_CPP
#define BOOK_CPP

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

class Book
{
private:
    int id;
    string title;
    string author;
    string genre;
    int year;
    double rating;   // 0.0 to 5.0

    // cut long text so the table stays straight
    static string shorten(string text, int width);

public:
    Book();
    Book(int id, string title, string author, string genre, int year, double rating);

    // getters
    int getId() const;
    string getTitle() const;
    string getAuthor() const;
    string getGenre() const;
    int getYear() const;
    double getRating() const;

    // setters
    void setTitle(string title);
    void setAuthor(string author);
    void setGenre(string genre);
    void setYear(int year);
    void setRating(double rating);

    // display
    void displayDetails() const;     // full details of one book
    void displayRow() const;         // one line in a table
    static void displayHeader();     // table heading
};

// ---------------- Function definitions ----------------

Book::Book()
{
    id = 0;
    title = "";
    author = "";
    genre = "";
    year = 0;
    rating = 0;
}

Book::Book(int id, string title, string author, string genre, int year, double rating)
{
    this->id = id;
    this->title = title;
    this->author = author;
    this->genre = genre;
    this->year = year;
    this->rating = rating;
}

int Book::getId() const { return id; }
string Book::getTitle() const { return title; }
string Book::getAuthor() const { return author; }
string Book::getGenre() const { return genre; }
int Book::getYear() const { return year; }
double Book::getRating() const { return rating; }

void Book::setTitle(string title) { this->title = title; }
void Book::setAuthor(string author) { this->author = author; }
void Book::setGenre(string genre) { this->genre = genre; }
void Book::setYear(int year) { this->year = year; }

void Book::setRating(double rating)
{
    if (rating >= 0 && rating <= 5)
        this->rating = rating;
}

string Book::shorten(string text, int width)
{
    if ((int)text.length() <= width)
        return text;
    return text.substr(0, width - 3) + "...";
}

void Book::displayDetails() const
{
    cout << "\n------------- Book Details -------------\n";
    cout << "ID     : " << id << endl;
    cout << "Title  : " << title << endl;
    cout << "Author : " << author << endl;
    cout << "Genre  : " << genre << endl;
    cout << "Year   : " << year << endl;
    cout << "Rating : " << fixed << setprecision(1) << rating << " / 5" << endl;
}

void Book::displayHeader()
{
    cout << left << setw(6) << "ID"
         << setw(28) << "Title"
         << setw(20) << "Author"
         << setw(17) << "Genre"
         << setw(6) << "Year"
         << "Rating" << endl;
    cout << "---------------------------------------------------------------------------------\n";
}

void Book::displayRow() const
{
    cout << left << setw(6) << id
         << setw(28) << shorten(title, 26)
         << setw(20) << shorten(author, 18)
         << setw(17) << shorten(genre, 16)
         << setw(6) << year
         << fixed << setprecision(1) << rating << endl;
}

#endif
