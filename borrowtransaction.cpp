#include "borrowtransaction.h"
#include <iostream>
using namespace std;
// doing OCP principle:BorrowTransaction extends the existing transaction interface.
// Borrowing behavior is implemented separately from other transactions.
BorrowTransaction::BorrowTransaction(string tid, string bid, string uid, ILoanCatalog& catalog): transaction(tid, bid, uid), catalog(catalog) {}
void BorrowTransaction::execute() { 
    catalog.borrow(getbookid(), getuserid()); 
}
void BorrowTransaction::displayinfo() const {
    cout << "Transaction Type: Borrow\nTransaction ID: " << gettransactionid()<< "\nBook ID: " << getbookid() << "\nUser ID: " << getuserid() << '\n';
}
