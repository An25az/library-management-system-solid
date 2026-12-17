#include "libraryservice.h"
using namespace std;
// SRP here: LibraryService will coordinate transactions and persistence.The actual borrowing rules are in Library and book.
void LibraryService::execute(transaction& action) {
    if (library.hastransaction(action.gettransactionid()))
        throw libraryexception("Transaction ID already exists.");
    if (library.gettransactioncount() >= 1000)
        throw libraryexception("Transaction capacity reached.");
    if (action.gettype() != "BORROW" && action.gettype() != "RETURN")
        throw libraryexception("Unsupported transaction type.");
    if (!library.findbook(action.getbookid()) || !library.finduser(action.getuserid()))
        throw libraryexception("Book or user ID was not found.");
    action.execute();// will validate the operation first, if failed save then reverse the state change.
    const string type = action.gettype();
    try {
        library.record({action.gettransactionid(), type,action.getbookid(), action.getuserid()});
        repository.save(library);
    } catch (...) {
        if (library.hastransaction(action.gettransactionid())) 
        library.removelasttransaction();
        if (type == "BORROW") 
        library.giveback(action.getbookid(), action.getuserid());
        else 
        library.borrow(action.getbookid(), action.getuserid());
        throw;
    }
}
