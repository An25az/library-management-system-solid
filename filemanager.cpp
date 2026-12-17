#include "filemanager.h"
#include <fstream>
#include <iomanip>
#include <cstdio>
using namespace std;
void FileManager::save(const Library& library) {
    const string temporary = filename + ".tmp";
    ofstream out(temporary);
    if (!out) 
    throw libraryexception("Cannot open temporary save file.");
    out << "PROJECT1_SOLID_V1\n" << library.getbookcount() << ' '<< library.getusercount() << ' ' << library.gettransactioncount() << '\n';
    for (int i = 0; i < library.getbookcount(); ++i) {
        book* b = library.getbook(i);
        out << quoted(b->getid()) << ' ' << quoted(b->gettitle()) << ' '<< quoted(b->getauthor()) << ' ' << quoted(b->getborrowerid()) << '\n';
    }
    for (int i = 0; i < library.getusercount(); ++i) {
        user* u = library.getuser(i);
        out << quoted(u->getid()) << ' ' << quoted(u->getname()) << ' '<< quoted(u->getemail()) << '\n';
    }
    for (int i = 0; i < library.gettransactioncount(); ++i) {
        TransactionRecord t = library.gettransaction(i);
        out << quoted(t.id) << ' ' << quoted(t.type) << ' '<< quoted(t.bookid) << ' ' << quoted(t.userid) << '\n';
    }
    out.close();
    if (!out) { 
        remove(temporary.c_str()); 
        throw libraryexception("Save write failed."); 
    }
    // backup to protect the previous save if replacement fails.
    const string backup = filename + ".bak";
    ifstream old(filename);
    bool exists = old.good();
    old.close();
    if (exists) {
        remove(backup.c_str());
        if (rename(filename.c_str(), backup.c_str()) != 0) {
            remove(temporary.c_str()); 
            throw libraryexception("Cannot back up save file.");
        }
    }
    if (rename(temporary.c_str(), filename.c_str()) != 0) {
        if (exists)
         rename(backup.c_str(), filename.c_str());
        remove(temporary.c_str()); 
        throw libraryexception("Cannot replace save file.");
    }
    if (exists) 
    remove(backup.c_str());
}
bool FileManager::load(Library& library) {
    ifstream in(filename);
    if (!in) 
    return false;
    string header;
    int bc, uc, tc;
    if (!(in >> header >> bc >> uc >> tc) || header != "PROJECT1_SOLID_V1" ||bc < 0 || bc > 100 || uc < 0 || uc > 100 || tc < 0 || tc > 1000)
        throw libraryexception("Invalid save header or counts.");
    Library loaded;
    string borrowedBook[100], borrowedUser[100];
    int loans = 0;
    for (int i = 0; i < bc; ++i) {
        string id, title, author, borrower;
        if (!(in >> quoted(id) >> quoted(title) >> quoted(author) >> quoted(borrower)))
            throw libraryexception("Corrupt book data.");
        book* b = new book(id, title, author);
        try { 
            loaded.addbook(b); 
        } catch (...) {
             delete b;
              throw; 
            }
        if (!borrower.empty()) { 
            borrowedBook[loans] = id; 
            borrowedUser[loans++] = borrower;
         }
    }
    for (int i = 0; i < uc; ++i) {
        string id, name, email;
        if (!(in >> quoted(id) >> quoted(name) >> quoted(email)))
            throw libraryexception("Corrupt user data.");
        user* u = new user(id, name, email);
        try {
             loaded.adduser(u); 
            } catch (...) { 
                delete u; 
                throw; }
    }
    for (int i = 0; i < loans; ++i) loaded.borrow(borrowedBook[i], borrowedUser[i]);
    for (int i = 0; i < tc; ++i) {
        TransactionRecord t;
        if (!(in >> quoted(t.id) >> quoted(t.type) >> quoted(t.bookid) >> quoted(t.userid)))
            throw libraryexception("Corrupt transaction data.");
        loaded.record(t);
    }
    string extra;
    if (in >> extra) 
    throw libraryexception("Unexpected trailing data.");
    if (in.bad()) 
    throw libraryexception("Read failure.");
    library.swapdata(loaded); // so only replace live state after a successful full load.
    return true;
}
