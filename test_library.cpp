#include "libraryservice.h"
#include "borrowtransaction.h"
#include "returntransaction.h"
#include <iostream>
#include <fstream>
#include <cstdio>
#include <functional>
using namespace std;
int checks = 0;
void check(bool ok, const string& label) {
    ++checks;
    if (!ok) 
    throw libraryexception("FAILED: " + label);
    cout << "PASS: " << label << '\n';
}
void rejects(const function<void()>& work, const string& label) {
    bool threw = false;
    try { 
        work(); 
    } catch (const libraryexception&) { 
        threw = true; 
    }
    check(threw, label);
}
class MemoryRepository : public IRepository {
public:
    int saves = 0;
    bool fail = false;
    void save(const Library&) override {
        if (fail) throw libraryexception("Simulated save failure.");
        ++saves;
    }
    bool load(Library&) override { 
        return false; 
    }
};
int main() {
    try {
        Library library;
        library.addbook(new book("B1", "Design Patterns", "GoF"));
        library.addbook(new book("B2", "C++", "Stroustrup"));
        library.adduser(new user("U1", "Ali", "ali@gmail.com"));
        library.adduser(new user("U2", "jake", "jake@gmail.com"));
        MemoryRepository repo;
        LibraryService service(library, repo);
        check(library.getbookcount() == 2, "Original pointer array books");
        check(library.getusercount() == 2, "Original pointer array users");
        check(library.findbook("B1")->isavailable(), "Book initially available");
        BorrowTransaction borrow("T1", "B1", "U1", library);
        transaction& polymorphic = borrow;
        service.execute(polymorphic);
        check(library.findbook("B1")->getborrowerid() == "U1", "Borrower identity saved");
        check(library.gettransactioncount() == 1, "Borrow transaction recorded");
        check(repo.saves == 1, "Dependency injected repository called");
        rejects([&]{ ReturnTransaction t("T2", "B1", "U2", library); service.execute(t); }, "Wrong user cannot return");
        check(library.findbook("B1")->getborrowerid() == "U1", "Wrong return preserves owner");
        check(library.gettransactioncount() == 1, "Wrong return not recorded");
        rejects([&]{ BorrowTransaction t("T3", "B1", "U2", library); service.execute(t); }, "Double borrow rejected");
        rejects([&]{ BorrowTransaction t("T4", "missing", "U1", library); service.execute(t); }, "Missing book rejected");
        rejects([&]{ BorrowTransaction t("T5", "B2", "missing", library); service.execute(t); }, "Missing user rejected");
        ReturnTransaction returned("T6", "B1", "U1", library); 
        service.execute(returned);
        check(library.findbook("B1")->isavailable(), "Correct return succeeds");
        check(library.gettransactioncount() == 2, "Return recorded");
        rejects([&]{ ReturnTransaction t("T7", "B1", "U1", library); service.execute(t); }, "Double return rejected");
        rejects([&]{ BorrowTransaction t("T1", "B2", "U1", library); service.execute(t); }, "Duplicate transaction ID rejected");
        check(library.findbook("B2")->isavailable(), "Duplicate ID preserves book");
        check(library.findbook("B1")->search("DESIGN"), "Case insensitive title search");
        check(library.findbook("B1")->search("gof"), "Case insensitive author search");
        check(!library.findbook("B1")->search(string(1000, 'x')), "Long search avoids underflow");
        check(!library.findbook("B1")->search(""), "Empty search safely rejected");
        check(library.finduser("U1")->search("ali"), "Partial user search");
        rejects([&]{ book* b = new book("B1", "Dup", "Author"); try { library.addbook(b); } catch (...) { delete b; throw; } }, "Duplicate book ID rejected");
        rejects([&]{ user* u = new user("U1", "Dup", "Email"); try { library.adduser(u); } catch (...) { delete u; throw; } }, "Duplicate user ID rejected");
        BorrowTransaction second("T8", "B2", "U2", library); service.execute(second);
        repo.fail = true;
        rejects([&]{ ReturnTransaction t("T9", "B2", "U2", library); service.execute(t); }, "Save failure reported");
        check(library.findbook("B2")->getborrowerid() == "U2", "Save failure restores borrower");
        check(library.gettransactioncount() == 3, "Save failure restores history");
        const string path = "solid_test_data.txt";
        FileManager files(path);
        files.save(library);
        Library loaded;
        check(files.load(loaded), "Persistence loads saved data");
        check(loaded.findbook("B2")->getborrowerid() == "U2", "Borrower persists");
        check(loaded.gettransactioncount() == 3, "History persists");
        check(loaded.hastransaction("T8"), "Transaction IDs persist");
        rejects([&]{ ReturnTransaction t("T10", "B2", "U1", loaded); t.execute(); }, "Ownership enforced after reloading");
        remove(path.c_str());
        { ofstream corrupt(path); corrupt << "BAD HEADER\n"; }
        rejects([&]{ files.load(loaded); }, "Corrupt data rejected");
        check(loaded.gettransactioncount() == 3, "Corrupt load preserves data");
        remove(path.c_str());
        cout << "\nALL " << checks << "  TESTS PASSED\n";
        return 0;
    } catch (const exception& error) {
        cerr << error.what() << '\n';
         return 1;
    }
}
