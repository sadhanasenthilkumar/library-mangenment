#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class Book {
public:
    int id;
    string title;
    string author;
    string status; // Available or Issued
};

string filename = "books.txt";

// Add Book
void addBook() {
    Book b;
    ofstream file(filename, ios::app);

    cout << "\nEnter Book ID: ";
    cin >> b.id;
    cin.ignore();

    cout << "Enter Title: ";
    getline(cin, b.title);

    cout << "Enter Author: ";
    getline(cin, b.author);

    b.status = "Available";

    file << b.id << "," << b.title << "," << b.author << "," << b.status << endl;
    file.close();

    cout << "\nBook Added Successfully!\n";
}

// Display Books
void displayBooks() {
    ifstream file(filename);
    string line;

    cout << "\n===== BOOK LIST =====\n";

    while (getline(file, line)) {
        cout << line << endl;
    }

    file.close();
}

// Search by Title
void searchByTitle() {
    ifstream file(filename);
    string line, searchTitle;
    bool found = false;

    cin.ignore();
    cout << "\nEnter Title: ";
    getline(cin, searchTitle);

    while (getline(file, line)) {
        if (line.find(searchTitle) != string::npos) {
            cout << line << endl;
            found = true;
        }
    }

    if (!found)
        cout << "Book Not Found!\n";

    file.close();
}

// Search by Author
void searchByAuthor() {
    ifstream file(filename);
    string line, searchAuthor;
    bool found = false;

    cin.ignore();
    cout << "\nEnter Author: ";
    getline(cin, searchAuthor);

    while (getline(file, line)) {
        if (line.find(searchAuthor) != string::npos) {
            cout << line << endl;
            found = true;
        }
    }

    if (!found)
        cout << "Book Not Found!\n";

    file.close();
}

// Issue Book
void issueBook() {
    int bookId;
    string line;
    bool found = false;

    cout << "\nEnter Book ID to Issue: ";
    cin >> bookId;

    ifstream file(filename);
    ofstream temp("temp.txt");

    while (getline(file, line)) {
        size_t pos = line.find(',');

        int id = stoi(line.substr(0, pos));

        if (id == bookId && line.find("Available") != string::npos) {
            line.replace(line.find("Available"), 9, "Issued");
            found = true;
        }

        temp << line << endl;
    }

    file.close();
    temp.close();

    remove(filename.c_str());
    rename("temp.txt", filename.c_str());

    if (found)
        cout << "Book Issued Successfully!\n";
    else
        cout << "Book Not Available!\n";
}

// Return Book
void returnBook() {
    int bookId;
    string line;
    bool found = false;

    cout << "\nEnter Book ID to Return: ";
    cin >> bookId;

    ifstream file(filename);
    ofstream temp("temp.txt");

    while (getline(file, line)) {
        size_t pos = line.find(',');

        int id = stoi(line.substr(0, pos));

        if (id == bookId && line.find("Issued") != string::npos) {
            line.replace(line.find("Issued"), 6, "Available");
            found = true;
        }

        temp << line << endl;
    }

    file.close();
    temp.close();

    remove(filename.c_str());
    rename("temp.txt", filename.c_str());

    if (found)
        cout << "Book Returned Successfully!\n";
    else
        cout << "Book Not Found!\n";
}

int main() {
    int choice;

    do {
        cout << "\n==============================";
        cout << "\n LIBRARY MANAGEMENT SYSTEM";
        cout << "\n==============================";
        cout << "\n1. Add Book";
        cout << "\n2. Display Books";
        cout << "\n3. Search By Title";
        cout << "\n4. Search By Author";
        cout << "\n5. Issue Book";
        cout << "\n6. Return Book";
        cout << "\n7. Exit";
        cout << "\nEnter Choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addBook();
                break;
            case 2:
                displayBooks();
                break;
            case 3:
                searchByTitle();
                break;
            case 4:
                searchByAuthor();
                break;
            case 5:
                issueBook();
                break;
            case 6:
                returnBook();
                break;
            case 7:
                cout << "\nThank You!\n";
                break;
            default:
                cout << "\nInvalid Choice!\n";
        }

    } while (choice != 7);

    return 0;
}
