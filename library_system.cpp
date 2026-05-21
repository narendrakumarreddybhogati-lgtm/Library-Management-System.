#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

class Book {
public:
    string id, title, author;
    bool isIssued;

    void inputBook() {
        cout << "Enter Book ID: "; cin >> id;
        cout << "Enter Title: "; cin.ignore(); getline(cin, title);
        cout << "Enter Author: "; getline(cin, author);
        isIssued = false;
    }

    void display() {
        cout << "ID: " << id << " | Title: " << title << " | Author: " << author 
             << " | Status: " << (isIssued ? "Issued" : "Available") << endl;
    }
};

void addBook() {
    Book b;
    b.inputBook();
    ofstream outFile("library_data.txt", ios::app);
    outFile << b.id << "|" << b.title << "|" << b.author << "|" << b.isIssued << endl;
    outFile.close();
    cout << "Book added successfully!\n";
}

void searchBook() {
    string query;
    cout << "Enter Title or Author to search: ";
    cin.ignore(); getline(cin, query);

    ifstream inFile("library_data.txt");
    string line;
    bool found = false;
    while (getline(inFile, line)) {
        if (line.find(query) != string::npos) {
            cout << "Match Found: " << line << endl;
            found = true;
        }
    }
    if (!found) cout << "No matching books found.\n";
    inFile.close();
}

int main() {
    int choice;
    do {
        cout << "\n--- LIBRARY MANAGEMENT ---\n1. Add Book\n2. Search Book\n3. Exit\nChoice: ";
        cin >> choice;
        if (choice == 1) addBook();
        else if (choice == 2) searchBook();
    } while (choice != 3);
    return 0;
}
