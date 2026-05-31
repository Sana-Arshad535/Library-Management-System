#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <limits>
#include<iomanip>
using namespace std;

class member {
public:
    int id;
    string name;
    bool isMember;

    member() : id(0), name(""), isMember(false) {}

    virtual void AddMember() {
        while (true) {
            cout << "\nEnter name: ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            getline(cin, name);

            if (name.empty() || name.find_first_not_of("0123456789") == string::npos) {
                cout << "Error: Member name cannot be empty or contain only numbers.\n";
            }
            else {
                break;
            }
        }

        while (true) {
            cout << "\nEnter id (positive integer): ";
            cin >> id;
            if (cin.fail() || id <= 0) {
                cout << "Invalid ID. Please enter a positive integer.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            else {
                break;
            }
        }

        isMember = true;
    }
    friend ostream& operator<<(ostream& os, const member& m) {
        os << "Name: " << m.name << ", ID: " << m.id << ", isMember: " << (m.isMember ? "Yes" : "No");
        return os;
    }


    friend istream& operator>>(istream& is, member& m) {
        cout << "Enter Name: ";
        is.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(is, m.name);

        cout << "Enter ID: ";
        is >> m.id;

        cout << "Is Member (1 for Yes, 0 for No): ";
        is >> m.isMember;

        return is;
    }

};

class Book {
public:
    int bookId;
    string title;
    string author;
    bool isIssued;

    Book() : bookId(0), title(""), author(""), isIssued(false) {}

    virtual void addBook() {
        while (true) {
            cout << "\nEnter book title: ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            getline(cin, title);


            if (title.empty() || title.find_first_not_of(" ") == string::npos) {
                cout << "Invalid input. Book title cannot be empty or whitespace.\n";
            }
            else if (title.find_first_of("0123456789") != string::npos) {
                cout << "Error: Book title cannot contain numbers.\n";
            }
            else {
                break;
            }
        }

        while (true) {
            cout << "\nEnter book id (positive integer): ";
            cin >> bookId;
            if (cin.fail() || bookId <= 0) {
                cout << "Invalid ID. Please enter a positive integer.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            else {
                break;
            }
        }

        while (true) {
            cout << "\nEnter book author name: ";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            getline(cin, author);

            if (author.empty() || author.find_first_not_of(" ") == string::npos) {
                cout << "Invalid input. Author name cannot be empty or whitespace.\n";
            }
            else if (author.find_first_of("0123456789") != string::npos) {
                cout << "Error: Author name cannot contain numbers.\n";
            }
            else {
                break;
            }
        }
    }
    friend ostream& operator<<(ostream& os, const Book& b) {
        os << "Title: " << b.title << ", ID: " << b.bookId << ", Author: " << b.author
            << ", Issued: " << (b.isIssued ? "Yes" : "No");
        return os;
    }

    friend istream& operator>>(istream& is, Book& b) {
        cout << "Enter Title: ";
        is.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(is, b.title);

        cout << "Enter Book ID: ";
        is >> b.bookId;

        cout << "Enter Author: ";
        is.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(is, b.author);

        cout << "Is Issued (1 for Yes, 0 for No): ";
        is >> b.isIssued;

        return is;
    }

};

class library {  // FIXED: Removed ": public member" inheritance
public:
    vector<Book> books;
    vector<member> members;

    void AddMember() {
        member newMember;
        newMember.AddMember();

        for (const auto& M : members) {
            if (M.id == newMember.id) {
                cout << "\n**** Member with this ID already exists! Cannot add again ****\n";
                return;
            }
        }

        members.push_back(newMember);
        cout << "\n***** Member added successfully ************\n";
    }

    void addBook() {
        int ID;
        char ch;

        while (true) {
            cout << "\nEnter your ID: ";
            cin >> ID;
            if (cin.fail() || ID <= 0) {
                cout << "Invalid ID. Please enter a positive integer.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            else {
                break;
            }
        }

        for (const auto& M : members) {
            if (M.id == ID) {
                Book newBook;
                newBook.addBook();
                for (const auto& book : books) {
                    if (book.bookId == newBook.bookId) {
                        cout << "\n**** Book with this ID already exists! Cannot add again ****\n";
                        return;
                    }
                }
                books.push_back(newBook);
                cout << "\n******** Book added successfully *************\n";
                return;
            }
        }

        cout << "\n****** You are not a member of this library. Please register first. ******\n";
        cout << "Do you want to register yourself (y/n): ";
        cin >> ch;
        if (ch == 'y' || ch == 'Y') {
            AddMember();
        }
    }
    void issueBook() {
        if (books.empty()) {
            cout << "\nNo books available.\n";
            return;
        }
        viewBooks();
        char ch;
        int ID, Bid;

        // Get valid member ID
        while (true) {
            cout << "\nEnter your ID: ";
            cin >> ID;
            if (cin.fail() || ID <= 0) {
                cout << "Invalid ID. Please enter a positive integer.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            else {
                break;
            }
        }

        for (auto& M : members) {
            if (M.id == ID) {
                while (true) {
                    // Get valid book ID
                    while (true) {
                        cout << "\nEnter book ID: ";
                        cin >> Bid;
                        if (cin.fail() || Bid <= 0) {
                            cout << "Invalid ID. Please enter a positive integer.\n";
                            cin.clear();
                            cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        }
                        else {
                            break;
                        }
                    }

                    // Check if book exists
                    bool bookFound = false;
                    for (auto& book : books) {
                        if (book.bookId == Bid) {
                            bookFound = true;
                            if (book.isIssued) {
                                cout << "\nBook is already issued.\n";
                            }
                            else {
                                book.isIssued = true;
                                cout << "\n******** Book issued successfully *********\n";
                            }
                            return;
                        }
                    }
                    if (!bookFound) {
                        cout << "\nBook not found. Please try again.\n";
                    }
                }
            }
        }
        cout << "\n****** You are not a member of this library. Please register first. ******\n";
        cout << "Do you want to register yourself (y/n): ";
        cin >> ch;
        if (ch == 'y' || ch == 'Y') {
            AddMember();
        }
    }


    void returnBook() {
        if (books.empty()) {
            cout << "\nNo books available.\n";
            return;
        }
        viewBooks();
        char ch;
        int ID, Bid;

        // Get valid member ID
        while (true) {
            cout << "\nEnter your ID: ";
            cin >> ID;
            if (cin.fail() || ID <= 0) {
                cout << "Invalid ID. Please enter a positive integer.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            else {
                break;
            }
        }

        for (auto& M : members) {
            if (M.id == ID) {
                while (true) {
                    // Get valid book ID
                    while (true) {
                        cout << "\nEnter book ID: ";
                        cin >> Bid;
                        if (cin.fail() || Bid <= 0) {
                            cout << "Invalid ID. Please enter a positive integer.\n";
                            cin.clear();
                            cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        }
                        else {
                            break;
                        }
                    }

                    // Check if book exists
                    bool bookFound = false;
                    for (auto& book : books) {
                        if (book.bookId == Bid) {
                            bookFound = true;
                            if (book.isIssued) {
                                book.isIssued = false;
                                cout << "\n**** Book returned successfully *****\n";
                            }
                            else {
                                cout << "\nBook was not issued.\n";
                            }
                            return;
                        }
                    }
                    if (!bookFound) {
                        cout << "\nBook not found. Please try again.\n";
                    }
                }
            }
        }
        cout << "\n****** You are not a member of this library. Please register first. ******\n";
        cout << "Do you want to register yourself (y/n): ";
        cin >> ch;
        if (ch == 'y' || ch == 'Y') {
            AddMember();
        }
    }


    void viewBooks() {
        if (books.empty()) {
            cout << "\nNo books available.\n";
            return;
        }

       
        cout << "\n----------------------------------------------------------------------------\n";
        cout << "|  No.  |         Title         |   ID   |       Author       |   Issued   |\n";
        cout << "----------------------------------------------------------------------------\n";

        
        for (size_t i = 0; i < books.size(); ++i) {
            cout << "| " << setw(5) << i + 1
                << " | " << setw(20) << left << books[i].title
                << " | " << setw(6) << books[i].bookId
                << " | " << setw(18) << left << books[i].author
                << " | " << setw(10) << (books[i].isIssued ? "Yes" : "No")
                << " |\n";
        }

       
        cout << "----------------------------------------------------------------------------\n";
    }


    void viewMembers() {
        if (members.empty()) {
            cout << "\nNo Members\n";
            return;
        }

     
        cout << "\n---------------------------------------------\n";
        cout << "|  No.  |         Name         |     ID     |\n";
        cout << "---------------------------------------------\n";

        
        for (size_t i = 0; i < members.size(); ++i) {
            cout << "| " << setw(5) << i + 1
                << " | " << setw(20) << left << members[i].name
                << " | " << setw(10) << members[i].id
                << " |\n";
        }
        cout << "---------------------------------------------\n";
    }


    void saveMembersToFile() {
        ofstream outFile("member.txt");
        if (outFile.is_open()) {
            for (const auto& member : members) {
                outFile << member.name << "|" << member.id << "|" << member.isMember << "\n";
            }
            outFile.close();
            cout << "\nMembers saved successfully.\n";
        }
        else {
            cout << "\nError: Could not open member.txt for writing.\n";
        }
    }

    void saveBooksToFile() {
        ofstream outFile("book.txt");
        if (outFile.is_open()) {
            for (const auto& book : books) {
                outFile << book.title << "|" << book.bookId << "|" << book.author << "|" << book.isIssued << "\n";
            }
            outFile.close();
            cout << "\nBooks saved successfully.\n";
        }
        else {
            cout << "\nError: Could not open book.txt for writing.\n";
        }
    }

    void loadMembersFromFile() {
        ifstream inFile("member.txt");
        if (inFile.is_open()) {
            member temp;
            string line;
            while (getline(inFile, line)) {
                stringstream ss(line);
                getline(ss, temp.name, '|');
                ss >> temp.id;
                ss.ignore();
                ss >> temp.isMember;
                members.push_back(temp);
                cout << "Loaded Member: " << temp.name << ", ID: " << temp.id << ", isMember: " << temp.isMember << endl;

            }
            inFile.close();
            cout << "\nMembers loaded successfully.\n";
        }
        else {
            cout << "\nError: Could not open member.txt for reading.\n";
        }
    }

    void loadBooksFromFile() {
        ifstream inFile("book.txt");
        if (inFile.is_open()) {
            Book temp;
            string line;
            while (getline(inFile, line)) {
                stringstream ss(line);
                getline(ss, temp.title, '|');
                ss >> temp.bookId;
                ss.ignore();
                getline(ss, temp.author, '|');
                ss >> temp.isIssued;
                books.push_back(temp);
                cout << "Loaded Book: " << temp.title << ", ID: " << temp.bookId << ", Author: " << temp.author << ", isIssued: " << temp.isIssued << endl;

            }
            inFile.close();
            cout << "\nBooks loaded successfully.\n";
        }
        else {
            cout << "\nError: Could not open book.txt for reading.\n";
        }
    }
    
};
int main() {
    library lib;
    int choice;

    // Load existing data from files
    lib.loadMembersFromFile();
    lib.loadBooksFromFile();

    do {
        cout << "\n========== LIBRARY MANAGEMENT SYSTEM ==========\n";
        cout << "1. Add Member\n";
        cout << "2. Add Book\n";
        cout << "3. Issue Book\n";
        cout << "4. Return Book\n";
        cout << "5. View All Books\n";
        cout << "6. View All Members\n";
        cout << "7. Save & Exit\n";
        cout << "===============================================\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch(choice) {
            case 1:
                lib.AddMember();
                break;
            case 2:
                lib.addBook();
                break;
            case 3:
                lib.issueBook();
                break;
            case 4:
                lib.returnBook();
                break;
            case 5:
                lib.viewBooks();
                break;
            case 6:
                lib.viewMembers();
                break;
            case 7:
                lib.saveMembersToFile();
                lib.saveBooksToFile();
                cout << "\nData saved. Goodbye!\n";
                break;
            default:
                cout << "\nInvalid choice. Please try again.\n";
        }
    } while(choice != 7);

    return 0;
}