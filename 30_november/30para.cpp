#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>
#include <sstream>

using namespace std;

class Book {
public:
    string title;
    int year;

    Book(string t, int y) {
        title = t;
        year = y;
    }
};

int readInt(string message) {
    string line;
    int number;

    while (true) {
        cout << message;
        getline(cin, line);

        stringstream ss(line);

        if (ss >> number) {
            ss >> ws;

            if (ss.eof()) {
                return number;
            }
        }

        cout << "Invalid number. Try again.\n";
    }
}

void addBook(vector<Book>& books) {
    string title;
    int year;

    cout << "Enter book title: ";
    getline(cin, title);

    if (title.empty()) {
        cout << "Title cannot be empty!\n";
        return;
    }

    year = readInt("Enter publication year: ");

    if (year < 0 || year > 2100) {
        cout << "Invalid year!\n";
        return;
    }

    books.push_back(Book(title, year));

    cout << "Book added successfully!\n";
}

void showBooks(const vector<Book>& books) {
    if (books.empty()) {
        cout << "Catalog is empty.\n";
        return;
    }

    cout << "\n=== BOOK CATALOG ===\n";

    for (const Book& book : books) {
        cout << "Title: " << book.title
             << " | Year: " << book.year << endl;
    }
}

void findBook(const vector<Book>& books) {
    string search;

    cout << "Enter title to search: ";
    getline(cin, search);

    bool found = false;

    for (const Book& book : books) {
        if (book.title.find(search) != string::npos) {
            cout << book.title << " - "
                 << book.year << endl;

            found = true;
        }
    }

    if (!found) {
        cout << "Book not found.\n";
    }
}

void deleteBook(vector<Book>& books) {
    string title;

    cout << "Enter exact title to delete: ";
    getline(cin, title);

    for (int i = 0; i < books.size(); i++) {
        if (books[i].title == title) {
            books.erase(books.begin() + i);

            cout << "Book deleted successfully!\n";
            return;
        }
    }

    cout << "Book not found.\n";
}

void sortBooks(vector<Book>& books, bool ascending) {
    if (ascending) {
        sort(books.begin(), books.end(),
            [](const Book& a, const Book& b) {
                return a.year < b.year;
            });
    }
    else {
        sort(books.begin(), books.end(),
            [](const Book& a, const Book& b) {
                return a.year > b.year;
            });
    }

    cout << "Books sorted successfully!\n";
}

void countBooks(const vector<Book>& books) {
    int year = readInt("Enter year: ");

    int count = 0;

    for (const Book& book : books) {
        if (book.year > year) {
            count++;
        }
    }

    cout << "Books published after " << year
         << ": " << count << endl;
}

bool saveBooks(const vector<Book>& books, const string& path) {
    ofstream file(path);

    if (!file.is_open()) {
        return false;
    }

    for (const Book& book : books) {
        file << book.title << '\n';
        file << book.year << '\n';

        if (!file) {
            return false;
        }
    }

    file.flush();

    if (!file) {
        return false;
    }

    file.close();

    return !file.fail();
}

bool loadBooks(vector<Book>& books, const string& path) {
    ifstream file(path);

    if (!file.is_open()) {
        return false;
    }

    vector<Book> tempBooks;
    string title;
    string yearLine;

    while (getline(file, title)) {

        if (title.empty()) {
            return false;
        }

        if (!getline(file, yearLine)) {
            return false;
        }

        stringstream ss(yearLine);
        int year;

        if (!(ss >> year)) {
            return false;
        }

        ss >> ws;

        if (!ss.eof() || year < 0 || year > 2100) {
            return false;
        }

        tempBooks.push_back(Book(title, year));
    }

    if (file.bad()) {
        return false;
    }

    books = tempBooks;

    return true;
}

int main() {
    vector<Book> books;

    int choice;

    do {
        cout << "\n===== BOOK CATALOG =====\n";
        cout << "1. Add book\n";
        cout << "2. Show all books\n";
        cout << "3. Find book\n";
        cout << "4. Delete book\n";
        cout << "5. Sort by year (ascending)\n";
        cout << "6. Sort by year (descending)\n";
        cout << "7. Count books after a year\n";
        cout << "8. Save books\n";
        cout << "9. Load books\n";
        cout << "0. Exit\n";

        choice = readInt("Choose an option: ");

        switch (choice) {
        case 1:
            addBook(books);
            break;

        case 2:
            showBooks(books);
            break;

        case 3:
            findBook(books);
            break;

        case 4:
            deleteBook(books);
            break;

        case 5:
            sortBooks(books, true);
            break;

        case 6:
            sortBooks(books, false);
            break;

        case 7:
            countBooks(books);
            break;

        case 8:
            if (saveBooks(books, "books.txt")) {
                cout << "Books saved successfully!\n";
            }
            else {
                cout << "Error saving books!\n";
            }
            break;

        case 9:
            if (loadBooks(books, "books.txt")) {
                cout << "Books loaded successfully!\n";
            }
            else {
                cout << "Error loading books! Catalog unchanged.\n";
            }
            break;

        case 0:
            cout << "Goodbye!\n";
            break;

        default:
            cout << "Invalid option!\n";
        }

    } while (choice != 0);

    return 0;
}

