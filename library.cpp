#include "library.h"
#include <iostream>
#include <utility>
using namespace std;
Library::~Library() {
     clear(); 
    }
void Library::clear() {
    for (int i = 0; i < bookcount; ++i) 
    delete books[i];
    for (int i = 0; i < usercount; ++i) 
    delete users[i];
    bookcount = usercount = transactioncount = 0;
}
void Library::swapdata(Library& other) noexcept {
    for (int i = 0; i < 100; ++i) { 
        swap(books[i], other.books[i]); 
        swap(users[i], other.users[i]); 
    }
    for (int i = 0; i < 1000; ++i) 
    swap(history[i], other.history[i]);
    swap(bookcount, other.bookcount); 
    swap(usercount, other.usercount);
    swap(transactioncount, other.transactioncount);
}
void Library::addbook(book* value) {
    if (!value) 
    throw libraryexception("Null book pointer.");
    if (bookcount == 100) 
    throw libraryexception("Book capacity reached.");
    if (findbook(value->getid()))
     throw libraryexception("Duplicate book ID.");
    if (!value->isavailable())
     throw libraryexception("Cannot add a borrowed book.");
    books[bookcount++] = value; // Library will take ownership after successful insertion.
}
void Library::adduser(user* value) {
    if (!value) 
    throw libraryexception("Null user pointer.");
    if (usercount == 100) 
    throw libraryexception("User capacity reached.");
    if (finduser(value->getid())) 
    throw libraryexception("Duplicate user ID.");
    users[usercount++] = value;
}
void Library::displaybooks() const {
    for (int i = 0; i < bookcount; ++i) { 
        books[i]->displayinfo();
         cout << '\n';
     }
}
void Library::displayusers() const {
    for (int i = 0; i < usercount; ++i) { 
        users[i]->displayinfo(); cout << '\n'; 
    }
}
book* Library::findbook(string id) const {
    for (int i = 0; i < bookcount; ++i) 
    if (books[i]->getid() == id) 
    return books[i];
    return nullptr;
}
user* Library::finduser(string id) const {
    for (int i = 0; i < usercount; ++i) 
    if (users[i]->getid() == id)
     return users[i];
    return nullptr;
}
void Library::searchbooks(string keyword) const {
    bool found = false;
    for (int i = 0; i < bookcount; ++i) 
    if (books[i]->search(keyword)) {
        books[i]->displayinfo(); 
        cout << '\n'; 
        found = true;
    }
    if (!found) 
    cout << "No books found.\n";
}
void Library::searchusers(string keyword) const {
    bool found = false;
    for (int i = 0; i < usercount; ++i) 
    if (users[i]->search(keyword)) {
        users[i]->displayinfo(); 
        cout << '\n'; found = true;
    }
    if (!found) 
    cout << "No users found.\n";
}
int Library::getbookcount() const { 
    return bookcount; 
}
int Library::getusercount() const {
     return usercount; 
    }
book* Library::getbook(int index) const { 
    return index >= 0 && index < bookcount ? books[index] : nullptr;
 }
user* Library::getuser(int index) const { 
    return index >= 0 && index < usercount ? users[index] : nullptr; 
}
void Library::borrow(string bookid, string userid) {
    book* b = findbook(bookid);
    if (!b || !finduser(userid))
     throw libraryexception("Book or user ID was not found.");
    b->borrowbook(userid);
}
void Library::giveback(string bookid, string userid) {
    book* b = findbook(bookid);
    if (!b || !finduser(userid))
     throw libraryexception("Book or user ID was not found.");
    b->returnbook(userid);
}
bool Library::hastransaction(string id) const {
    for (int i = 0; i < transactioncount; ++i) 
    if (history[i].id == id)
     return true;
    return false;
}
void Library::record(TransactionRecord item) {
    if (transactioncount == 1000) 
    throw libraryexception("Transaction capacity reached.");
    if (item.id.empty() || hastransaction(item.id)) 
    throw libraryexception("Invalid or duplicate transaction ID.");
    if ((item.type != "BORROW" && item.type != "RETURN") ||!findbook(item.bookid) || !finduser(item.userid)) 
    throw libraryexception("Invalid transaction record.");
    history[transactioncount] = item;
    ++transactioncount;
}
int Library::gettransactioncount() const { 
    return transactioncount; 
}
TransactionRecord Library::gettransaction(int index) const {
    if (index < 0 || index >= transactioncount)
     throw libraryexception("Invalid history index.");
    return history[index];
}
void Library::displayhistory() const {
    if (!transactioncount)
     cout << "No transactions yet.\n";
    for (int i = 0; i < transactioncount; ++i)
        cout << history[i].id << " | " << history[i].type << " | "<< history[i].bookid << " | " << history[i].userid << '\n';
}

void Library::removelasttransaction() { 
    if (transactioncount > 0)
     --transactioncount; 
    }
