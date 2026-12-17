#include "book.h"
#include "libraryexception.h"
#include <iostream>
#include <cctype>
using namespace std;

namespace {
string lowered(string s) {
    for (char& c : s)
     c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    return s;
}
}
book::book(string id, string title, string author): libraryitem(id, title), author(author) {
    if (author.empty())
     throw 
    libraryexception("Author is required.");
}
string book::getauthor() const { 
    return author;
 }
string book::getborrowerid() const { 
    return borrowerid; 
}
bool book::isavailable() const { 
    return borrowerid.empty(); 
}
void book::borrowbook(string userid) {
    if (userid.empty())
     throw 
    libraryexception("User ID is required.");
    if (!isavailable()) 
    throw libraryexception("Book is not available.");
    borrowerid = userid;
}
void book::returnbook(string userid) {
    if (isavailable()) 
    throw libraryexception("Book is already available.");
    if (borrowerid != userid)
     throw libraryexception("Only the original borrower can return this book.");
    borrowerid.clear();
}
bool book::search(string keyword) const {
    if (keyword.empty()) return false;
    return lowered(gettitle()).find(lowered(keyword)) != string::npos || lowered(author).find(lowered(keyword)) != string::npos;// string::find should avoid index underflow
}
void book::displayinfo() const {
    cout << "Book ID: " << getid() << '\n';
    cout << "Title: " << gettitle() << '\n';
    cout << "Author: " << author << '\n';
    if (isavailable()) 
    cout << "Status: Available\n";
    else 
    cout << "Status: Borrowed by " << borrowerid << '\n';
}
