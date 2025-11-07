#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class Book {
    int id;
    string title;
    string author;
    bool issued;

public:
    Book(int i = 0, string t = "", string a = "", bool s = false)
        : id(i), title(t), author(a), issued(s) {}

    void input(int i) {
        id = i;
        cout << "\nEnter Book Title: ";
        cin >> title;
        cout << "Enter Author Name: ";
        cin >> author;
        issued = false;
    }

    void show() const {
        cout << "\nBook ID: " << id
             << "\nTitle: " << title
             << "\nAuthor: " << author
             << "\nStatus: " << (issued ? "Issued" : "Available") << endl;
    }

    void issue() {
        if (!issued) {
            issued = true;
            cout << "\nBook issued successfully!\n";
        } else {
            cout << "\nBook already issued!\n";
        }
    }

    void ret() {
        if (issued) {
            issued = false;
            cout << "\nBook returned successfully!\n";
        } else {
            cout << "\nBook was not issued!\n";
        }
    }

    int getID() const { return id; }

    void writeToFile(ofstream &file) const {
        file << "ID: " << id << "\nTitle: " << title
             << "\nAuthor: " << author
             << "\nStatus: " << (issued ? "Issued" : "Available") << "\n\n";
    }
};

class Library {
    Book books[200];
    int count;

public:
    Library() {
        count = 10;
        books[0] = Book(1, "advanced enginnering maths ", "ns agarwal ");
        books[1] = Book(2, "Java", "James");
        books[2] = Book(3, "Python", "Guido");
        books[3] = Book(4, "HTML", "Tim");
        books[4] = Book(5, "CSS", "Hakon");
        books[5] = Book(6, "JavaScript", "Brendan");
        books[6] = Book(7, "SQL", "Donald");
        books[7] = Book(8, "DSA", "Anand");
        books[8] = Book(9, "PHP", "Rasmus");
        books[9] = Book(10, "Kotlin", "JetBrains");
        saveToFile();
    }

    void addBook() {
        if (count >= 200) {
            cout << "\nLibrary full!\n";
            return;
        }
        books[count].input(count + 1);
        count++;
        saveToFile();
        cout << "\nBook added successfully!\n";
    }

    void showBooks() const {
        if (count == 0) {
            cout << "\nNo books available!\n";
            return;
        }
        for (int i = 0; i < count; i++)
            books[i].show();
    }

    void issueBook() {
        int id;
        cout << "\nEnter Book ID to issue: ";
        cin >> id;
        for (int i = 0; i < count; i++) {
            if (books[i].getID() == id) {
                books[i].issue();
                saveToFile();
                return;
            }
        }
        cout << "\nBook not found!\n";
    }

    void returnBook() {
        int id;
        cout << "\nEnter Book ID to return: ";
        cin >> id;
        for (int i = 0; i < count; i++) {
            if (books[i].getID() == id) {
                books[i].ret();
                saveToFile();
                return;
            }
        }
        cout << "\nBook not found!\n";
    }

    void saveToFile() const {
        ofstream file("books.txt");
        if (!file) {
            cout << "Error opening file!\n";
            return;
        }

        for (int i = 0; i < count; i++) {
            file << "Book " << i + 1 << ":\n";
            books[i].writeToFile(file);
        }
        file.close();
    }
};

int main() {
    Library lib;
    int choice;

    do {
        cout << "\n===== LIBRARY MANAGEMENT MENU =====\n"
             << "1. Add Book\n2. Show All Books\n3. Issue Book\n4. Return Book\n5. Exit\n"
             << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: lib.addBook(); break;
            case 2: lib.showBooks(); break;
            case 3: lib.issueBook(); break;
            case 4: lib.returnBook(); break;
            case 5: cout << "\nExiting... Goodbye!\n"; break;
            default: cout << "\nInvalid choice! Try again.\n";
        }
    } while (choice != 5);

    return 0;
}