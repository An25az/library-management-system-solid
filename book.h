#pragma once
#include "libraryitem.h"
#include "searchable.h"
using namespace std;
// implementing SRP:The book class manages book information and borrowing status.
class book : public libraryitem, public searchable {
    string author;
    string borrowerid; // solving ownership issue from last time.
public:
    book(string id, string title, string author);
    string getauthor() const;
    string getborrowerid() const;
    bool isavailable() const;
    void borrowbook(string userid);
    void returnbook(string userid);
    bool search(string keyword) const override;
    void displayinfo() const override;
};
