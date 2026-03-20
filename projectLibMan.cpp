#include <iostream>
#include <fstream>
#include <vector>
#include <ctime>
using namespace std;

class Book {
public:
    int id;
    string name;
    string author;
    bool issued;
    string issuedTo;
    int issueDate; // day count

    Book(int i, string n, string a) {
        id = i;
        name = n;
        author = a;
        issued = false;
        issuedTo = "None";
        issueDate = 0;
    }
};

vector<Book> library;

// Save to file
void saveToFile() {
    ofstream file("library.txt");
    for (auto &b : library) {
        file << b.id << "," << b.name << "," << b.author << ","
             << b.issued << "," << b.issuedTo << "," << b.issueDate << "\n";
    }
    file.close();
}

// Load from file
void loadFromFile() {
    ifstream file("library.txt");
    library.clear();

    int id, issued, issueDate;
    string name, author, issuedTo;
    char comma;

    while (file >> id >> comma) {
        getline(file, name, ',');
        getline(file, author, ',');
        file >> issued >> comma;
        getline(file, issuedTo, ',');
        file >> issueDate;

        Book b(id, name, author);
        b.issued = issued;
        b.issuedTo = issuedTo;
        b.issueDate = issueDate;

        library.push_back(b);
    }
    file.close();
}

// Add Book
void addBook() {
    int id;
    string name, author;

    cout << "Enter ID: ";
    cin >> id;
    cin.ignore();

    cout << "Enter Name: ";
    getline(cin, name);

    cout << "Enter Author: ";
    getline(cin, author);

    library.push_back(Book(id, name, author));
    saveToFile();

    cout << "Book Added!\n";
}

// Display
void displayBooks() {
    for (auto &b : library) {
        cout << "\nID: " << b.id
             << "\nName: " << b.name
             << "\nAuthor: " << b.author
             << "\nStatus: " << (b.issued ? "Issued" : "Available");

        if (b.issued)
            cout << "\nIssued To: " << b.issuedTo;

        cout << "\n";
    }
}

// Search
void searchBook() {
    int id;
    cout << "Enter ID: ";
    cin >> id;

    for (auto &b : library) {
        if (b.id == id) {
            cout << "Found: " << b.name << endl;
            return;
        }
    }
    cout << "Not Found\n";
}

// Issue
void issueBook() {
    int id;
    string student;
    cout << "Enter ID: ";
    cin >> id;
    cin.ignore();

    for (auto &b : library) {
        if (b.id == id && !b.issued) {
            cout << "Enter Student Name: ";
            getline(cin, student);

            b.issued = true;
            b.issuedTo = student;
            b.issueDate = time(0) / (60 * 60 * 24);

            saveToFile();
            cout << "Issued!\n";
            return;
        }
    }
    cout << "Not Available\n";
}

// Return + Fine
void returnBook() {
    int id;
    cout << "Enter ID: ";
    cin >> id;

    for (auto &b : library) {
        if (b.id == id && b.issued) {
            int today = time(0) / (60 * 60 * 24);
            int days = today - b.issueDate;

            int fine = (days > 7) ? (days - 7) * 5 : 0;

            cout << "Days: " << days << " Fine: ₹" << fine << endl;

            b.issued = false;
            b.issuedTo = "None";

            saveToFile();
            cout << "Returned!\n";
            return;
        }
    }
    cout << "Invalid ID\n";
}

// Delete
void deleteBook() {
    int id;
    cout << "Enter ID: ";
    cin >> id;

    for (auto it = library.begin(); it != library.end(); it++) {
        if (it->id == id) {
            library.erase(it);
            saveToFile();
            cout << "Deleted!\n";
            return;
        }
    }
    cout << "Not Found\n";
}

// Login
bool login() {
    string user, pass;
    cout << "Username: ";
    cin >> user;
    cout << "Password: ";
    cin >> pass;

    return (user == "admin" && pass == "1234");
}

// Main
int main() {
    if (!login()) {
        cout << "Access Denied\n";
        return 0;
    }

    loadFromFile();

    int choice;
    do {
        cout << "\n1.Add 2.Display 3.Search 4.Issue 5.Return 6.Delete 7.Exit\n";
        cin >> choice;

        switch (choice) {
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3: searchBook(); break;
            case 4: issueBook(); break;
            case 5: returnBook(); break;
            case 6: deleteBook(); break;
        }
    } while (choice != 7);

    return 0;
}