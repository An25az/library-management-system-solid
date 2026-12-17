#pragma once
#include <string>
using namespace std;
class transaction {
    string transactionid, bookid, userid;
public:
    transaction(string transactionid, string bookid, string userid);
    virtual ~transaction() = default;
    string gettransactionid() const;
    string getbookid() const;
    string getuserid() const;
   // LSP here: Every derived transaction provides these operations.a transaction reference can execute either subclass. 
    virtual string gettype() const = 0;
    virtual void execute() = 0;
    virtual void displayinfo() const = 0;
};
