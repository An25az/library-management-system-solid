#pragma once
#include "transaction.h"
#include "library.h"
using namespace std;
// OCP here : ReturnTransaction will add return behavior using same interface.so base transaction class will not need to be modified.
class ReturnTransaction : public transaction {
    // DIP: ReturnTransaction will use the same abstraction, so i can use different catalog implementations without changing this class.
    ILoanCatalog& catalog;
public:
    ReturnTransaction(string transactionid, string bookid, string userid, ILoanCatalog& catalog);
    string gettype() const override { 
        return "RETURN"; 
    }
    void execute() override;
    void displayinfo() const override;
};
