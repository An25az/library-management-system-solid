#include <iostream>
#include <string>
#include "library.h"
#include "borrowtransaction.h"
#include "returntransaction.h"
#include "libraryservice.h"
using namespace std;
int main() {
    Library library;
    FileManager files;
    LibraryService service(library, files);
    try {
        if (!service.load()) {
            library.addbook(new book("B01", "OOP", "Go4"));
            library.addbook(new book("B02", "Why Is My Code Not Working", "Anas Mohsin"));
            library.addbook(new book("B03", "Charlie & chocolate factory", "Roahl Dahl"));
            library.addbook(new book("B04", "Harry potter", "JK Rowling"));
            library.adduser(new user("U1", "Anas Mohsin", "anas@email.com"));
            library.adduser(new user("U2", "Maxen Briggs", "max@email.com"));
            service.save();
        }
    } catch (const exception& error) {
        cerr << "Startup error: " << error.what() << '\n'; return 1;
    }
    string choice;
    while (true) {
        cout << "\nADAPTIVE LIBRARY SYSTEM\n"<< "1. Display Books\n2. Display Users\n3. Search Books\n"<< "4. Search Users\n5. Borrow Book\n6. Return Book\n"<< "7. Save Data\n8. Exit\n9. Transaction History\nChoice: ";
        if (!getline(cin, choice)) 
        break;
        try {
            if (choice == "1") 
            library.displaybooks();
            else if (choice == "2") 
            library.displayusers();
            else if (choice == "3" || choice == "4") {
                string keyword;
                cout << "Search keyword: "; 
                getline(cin, keyword);
                if (choice == "3") 
                library.searchbooks(keyword);
                else
                 library.searchusers(keyword);
            }
             else if (choice == "5" || choice == "6") {
                string bid, uid, tid;
                cout << "Book ID: "; getline(cin, bid);
                cout << "User ID: "; getline(cin, uid);
                cout << "Transaction ID: "; getline(cin, tid);
                if (choice == "5") {
                    BorrowTransaction t(tid, bid, uid, library);
                    transaction& operation = t;
                    service.execute(operation);
                    operation.displayinfo();
                } 
                else {
                    ReturnTransaction t(tid, bid, uid, library);
                    transaction& operation = t;
                    service.execute(operation);
                    operation.displayinfo();
                }
                cout << "Transaction completed and saved.\n";
            } 
            else if (choice == "7") {
                service.save();
                 cout << "Data saved.\n";
            } 
            else if (choice == "8") 
            break;
            else if (choice == "9") 
            library.displayhistory();
            else
             cout << "Invalid choice.\n";
        } catch (const exception& error) {
            cout << "ERROR: " << error.what() << '\n';
        }
    }
    return 0;
}
