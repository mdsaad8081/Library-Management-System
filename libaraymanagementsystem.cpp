#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

struct Book {
    int id;
    string title;
    bool isIssued = false;
};

class Library {
    vector<Book> books;
    const string filename = "books.txt";

public:
    void addBook() {
        Book b;
        cout << "Enter Book ID: "; cin >> b.id;
        cout << "Enter Title: "; cin.ignore(); getline(cin, b.title);
        books.push_back(b);
        saveToFile();
    }

    void issueBook() {
        int id;
        cout << "Enter Book ID to issue: ";
        cin >> id;
        for (auto& b : books) {
            if (b.id == id && !b.isIssued) {
                b.isIssued = true;
                cout << "Book issued.\n";
                saveToFile();
                return;
            }
        }
        cout << "Book not available.\n";
    }

    void viewBooks() {
        loadFromFile();
        for (auto& b : books)
            cout << b.id << " - " << b.title << " [" << (b.isIssued ? "Issued" : "Available") << "]\n";
    }

    void saveToFile() {
        ofstream out(filename);
        for (auto& b : books)
            out << b.id << "," << b.title << "," << b.isIssued << "\n";
    }

    void loadFromFile() {
        books.clear();
        ifstream in(filename);
        Book b;
        string line;
        while (getline(in, line)) {
            size_t p1 = line.find(','), p2 = line.rfind(',');
            b.id = stoi(line.substr(0, p1));
            b.title = line.substr(p1 + 1, p2 - p1 - 1);
            b.isIssued = stoi(line.substr(p2 + 1));
            books.push_back(b);
        }
    }
};

int main() {
    Library lib;
    int choice;
    do {
        cout << "\n1. Add Book\n2. Issue Book\n3. View Books\n4. Exit\nChoice: ";
        cin >> choice;
        if (choice == 1) lib.addBook();
        else if (choice == 2) lib.issueBook();
        else if (choice == 3) lib.viewBooks();
    } while (choice != 4);
}
