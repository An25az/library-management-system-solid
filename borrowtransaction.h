#pragma once
#include "transaction.h"
#include "library.h"
using namespace std;
class BorrowTransaction : public transaction {
    //  For DIP: BorrowTransaction depends on the ILoanCatalog abstraction instead of depending directly on the Library class.
    ILoanCatalog& catalog;
public:
    BorrowTransaction(string transactionid, string bookid, string userid, ILoanCatalog& catalog);
    string gettype() const override { return "BORROW"; }
    void execute() override;
    void displayinfo() const override;
};
