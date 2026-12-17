#include "returntransaction.h"
#include <iostream>
using namespace std;
ReturnTransaction::ReturnTransaction(string tid, string bid, string uid, ILoanCatalog& catalog): transaction(tid, bid, uid), catalog(catalog) {}
void ReturnTransaction::execute() { 
    catalog.giveback(getbookid(), getuserid());
 }
void ReturnTransaction::displayinfo() const {
    cout << "Transaction Type: Return\nTransaction ID: " << gettransactionid() << "\nBook ID: " << getbookid() << "\nUser ID: " << getuserid() << '\n';
}
