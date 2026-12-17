#include "transaction.h"
#include "libraryexception.h"
using namespace std;
// OCP here: This abstract class will define common transaction behavior.New transaction types can extend it without changing this interface.
transaction::transaction(string tid, string bid, string uid): transactionid(tid), bookid(bid), userid(uid) {
    if (tid.empty() || bid.empty() || uid.empty()) 
    throw libraryexception("Transaction fields cannot be empty.");
}
string transaction::gettransactionid() const { 
    return transactionid; 
}
string transaction::getbookid() const { 
    return bookid; 
}
string transaction::getuserid() const {
     return userid; 
    }
