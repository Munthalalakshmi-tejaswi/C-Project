#include <iostream>
#include <string>
using namespace std;

// Book structure (Node in Linked List)
struct Book {
    int id;
    string title;
    string author;
    Book* next;
};

// Linked list class for library
class Library {
private:
    Book* head;

public:
    Library() {
        head = NULL;
    }

    void addBook(int id, string title, string author) {
        Book* newBook = new Book;
        newBook->id = id;
        newBook->title = title;
        newBook->author = author;
        newBook->next = NULL;

        if (head == NULL) {
            head = newBook;
        } else {
            Book* temp = head;
            while (temp->next != NULL) {
                temp = temp->next;
            }
            temp->next = newBook;
        }
        cout << "Book added successfully!\n";
    }

    void displayBooks() {
        if (head == NULL) {
            cout << "No books in the library.\n";
            return;
        }
        Book* temp = head;
        cout << "\nLibrary Books:\n";
        while (temp != NULL) {
            cout << "ID: " << temp->id << ", Title: " << temp->title
                 << ", Author: " << temp->author << "\n";
            temp = temp->next;
        }
    }

    void searchBook(int id) {
        Book* temp = head;
        while (temp != NULL) {
            if (temp->id == id) {
                cout << "Book Found - ID: " << temp->id
                     << ", Title: " << temp->title
                     << ", Author: " << temp->author << "\n";
                return;
            }
            temp = temp->next;
        }
        cout << "Book not found.\n";
    }

    void deleteBook(int id) {
        if (head == NULL) {
            cout << "No books to delete.\n";
            return;
        }
        if (head->id == id) {
            Book* temp = head;
            head = head->next;
            delete temp;
            cout << "Book deleted successfully!\n";
            return;
        }
        Book* prev = head;
        Book* curr = head->next;
        while (curr != NULL) {
            if (curr->id == id) {
                prev->next = curr->next;
                delete curr;
                cout << "Book deleted successfully!\n";
                return;
            }
            prev = curr;
            curr = curr->next;
        }
        cout << "Book not found.\n";
    }

    ~Library() {
        Book* temp;
        while (head != NULL) {
            temp = head;
            head = head->next;
            delete temp;
        }
    }
};

// Main menu
int main() {
    Library lib;
    int choice, id;
    string title, author;

    while (true) {
        cout << "\n--- Library Management System ---\n";
        cout << "1. Add Book\n";
        cout << "2. Display All Books\n";
        cout << "3. Search Book by ID\n";
        cout << "4. Delete Book by ID\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter Book ID: ";
                cin >> id;
                cin.ignore();
                cout << "Enter Title: ";
                getline(cin, title);
                cout << "Enter Author: ";
                getline(cin, author);
                lib.addBook(id, title, author);
                break;
            case 2:
                lib.displayBooks();
                break;
            case 3:
                cout << "Enter Book ID to search: ";
                cin >> id;
                lib.searchBook(id);
                break;
            case 4:
                cout << "Enter Book ID to delete: ";
                cin >> id;
                lib.deleteBook(id);
                break;
            case 5:
                cout << "Exiting...\n";
                return 0;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    }
}

