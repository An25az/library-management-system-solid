#pragma once
#include "book.h"
#include "user.h"
#include "libraryexception.h"
using namespace std;
// implementing ISP: Transactions only need borrowing and returning operations.
// This interface will avoid exposing the entire Library class to them.
// ISP / DIP here : transactions will need only these two operations, not the whole Library interface.
class ILoanCatalog {
public:
    virtual ~ILoanCatalog() = default;
    virtual void borrow(string bookid, string userid) = 0;
    virtual void giveback(string bookid, string userid) = 0;
};
struct TransactionRecord {
    string id;
    string type;
    string bookid;
    string userid;
};
class Library : public ILoanCatalog {
    book* books[100]{};
    user* users[100]{};
    TransactionRecord history[1000];
    int bookcount = 0; 
    int usercount = 0; 
    int transactioncount = 0;
public:
    Library() = default;
    ~Library();
    Library(const Library&) = delete;
    Library& operator=(const Library&) = delete;
    void addbook(book* value);
    void adduser(user* value);
    void displaybooks() const;
    void displayusers() const;
    book* findbook(string id) const;
    user* finduser(string id) const;
    void searchbooks(string keyword) const;
    void searchusers(string keyword) const;
    int getbookcount() const;
    int getusercount() const;
    book* getbook(int index) const;
    user* getuser(int index) const;
    void borrow(string bookid, string userid) override;
    void giveback(string bookid, string userid) override;
    void record(TransactionRecord item);
    bool hastransaction(string id) const;
    int gettransactioncount() const;
    TransactionRecord gettransaction(int index) const;
    void displayhistory() const;
    void removelasttransaction();
    void clear();
    void swapdata(Library& other) noexcept;
};
