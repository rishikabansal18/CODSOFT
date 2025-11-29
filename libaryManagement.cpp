#include <iostream>
#include <vector>
#include <string>
#include <ctime>

using namespace std;

struct Book {
    string title;
    string author;
    string isbn;
    bool isAvailable;
    time_t checkoutDate;

    Book(string t, string a, string i) : title(t), author(a), isbn(i), isAvailable(true), checkoutDate(0) {}
};

vector<Book> library;

void addBook() {
    string title, author, isbn;
    cout << "Enter title: "; cin.ignore(); getline(cin, title);
    cout << "Enter author: "; getline(cin, author);
    cout << "Enter ISBN: "; getline(cin, isbn);
    library.push_back(Book(title, author, isbn));
    cout << "Book added successfully!\n";
}

void searchBook() {
    string keyword;
    cout << "Enter title, author, or ISBN to search: ";
    cin.ignore(); getline(cin, keyword);

    bool found = false;
    for (const auto& book : library) {
        if (book.title == keyword || book.author == keyword || book.isbn == keyword) {
            cout << "\nTitle: " << book.title
                 << "\nAuthor: " << book.author
                 << "\nISBN: " << book.isbn
                 << "\nStatus: " << (book.isAvailable ? "Available" : "Checked Out") << "\n";
            found = true;
        }
    }
    if (!found) cout << "No matching book found.\n";
}

void checkoutBook() {
    string isbn;
    cout << "Enter ISBN to checkout: ";
    cin.ignore(); getline(cin, isbn);

    for (auto& book : library) {
        if (book.isbn == isbn && book.isAvailable) {
            book.isAvailable = false;
            book.checkoutDate = time(0);
            cout << "Book checked out successfully!\n";
            return;
        }
    }
    cout << "Book not available or not found.\n";
}

void returnBook() {
    string isbn;
    cout << "Enter ISBN to return: ";
    cin.ignore(); getline(cin, isbn);

    for (auto& book : library) {
        if (book.isbn == isbn && !book.isAvailable) {
            book.isAvailable = true;
            time_t now = time(0);
            double days = difftime(now, book.checkoutDate) / (60 * 60 * 24);
            if (days > 14) {
                double fine = (days - 14) * 2; // ₹2 per day overdue
                cout << "Book returned. Fine: ₹" << fine << "\n";
            } else {
                cout << "Book returned. No fine.\n";
            }
            return;
        }
    }
    cout << "Book not found or already returned.\n";
}

int main() {
    int choice;
    do {
        cout << "\n--- LIBRARY MANAGEMENT MENU ---\n";
        cout << "1. Add Book\n";
        cout << "2. Search Book\n";
        cout << "3. Checkout Book\n";
        cout << "4. Return Book\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addBook(); break;
            case 2: searchBook(); break;
            case 3: checkoutBook(); break;
            case 4: returnBook(); break;
            case 5: cout << "Exiting Library System. Goodbye!\n"; break;
            default: cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 5);

    return 0;
}
