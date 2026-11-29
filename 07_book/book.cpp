
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

class Book {
private:
    string name;
    int year;

public:
    Book(string n, int y) {
        name = n;
        year = y;
    }

    string getName() {
        return name;
    }

    int getYear() {
        return year;
    }
};

void addBook(vector<Book>& books) {
    string name;
    int year;

    cout << "Enter book name: ";
    getline(cin, name);

    if (name.empty()) {
        cout << "Name cannot be empty!\n";
        return;
    }

    cout << "Enter year: ";
    if (!(cin >> year)) {
        cout << "Invalid year!\n";
        cin.clear();
        cin.ignore(1000, '\n');
        return;
    }
    cin.ignore(1000, '\n');

    if (year <= 0) {
        cout << "Invalid year!\n";
        return;
    }

    books.push_back(Book(name, year));
    cout << "Book added!\n";
}

void printBooks(vector<Book>& books) {
    if (books.empty()) {
        cout << "Catalog is empty!\n";
        return;
    }

    for (int i = 0; i < books.size(); i++) {
        cout << i + 1 << ". " << books[i].getName()
             << " - " << books[i].getYear() << endl;
    }
}

void sortAscending(vector<Book>& books) {
    sort(books.begin(), books.end(),
        [](Book a, Book b) {
            return a.getYear() < b.getYear();
        });

    cout << "Sorted by year ascending!\n";
    printBooks(books);
}

void sortDescending(vector<Book>& books) {
    sort(books.begin(), books.end(),
        [](Book a, Book b) {
            return a.getYear() > b.getYear();
        });

    cout << "Sorted by year descending!\n";
    printBooks(books);
}

void searchBook(vector<Book>& books) {
    if (books.empty()) {
        cout << "Catalog is empty!\n";
        return;
    }

    string text;
    bool found = false;

    cout << "Enter title to search: ";
    getline(cin, text);

    for (int i = 0; i < books.size(); i++) {
        if (books[i].getName().find(text) != string::npos) {
            cout << books[i].getName()
                 << " - " << books[i].getYear() << endl;
            found = true;
        }
    }

    if (!found) {
        cout << "Nothing found.\n";
    }
}

void countBooks(vector<Book>& books) {
    int year;

    cout << "Enter year: ";
    if (!(cin >> year)) {
        cout << "Invalid year!\n";
        cin.clear();
        cin.ignore(1000, '\n');
        return;
    }
    cin.ignore(1000, '\n');

    int count = count_if(books.begin(), books.end(),
        [year](Book b) {
            return b.getYear() > year;
        });

    cout << "Books after " << year << ": " << count << endl;
}

int main() {
    vector<Book> books;
    int choice;

    while (true) {
        cout << "\n--- Book Catalog ---\n";
        cout << "1. Add book\n";
        cout << "2. Show books\n";
        cout << "3. Sort by year ascending\n";
        cout << "4. Sort by year descending\n";
        cout << "5. Search book\n";
        cout << "6. Count books after year\n";
        cout << "0. Exit\n";
        cout << "Choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid command!\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }
        cin.ignore(1000, '\n');

        if (choice == 1) {
            addBook(books);
        }
        else if (choice == 2) {
            printBooks(books);
        }
        else if (choice == 3) {
            sortAscending(books);
        }
        else if (choice == 4) {
            sortDescending(books);
        }
        else if (choice == 5) {
            searchBook(books);
        }
        else if (choice == 6) {
            countBooks(books);
        }
        else if (choice == 0) {
            cout << "Exit.\n";
            break;
        }
        else {
            cout << "Unknown command!\n";
        }
    }

    return 0;
}

