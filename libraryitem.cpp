#include "libraryitem.h"
#include "libraryexception.h"
using namespace std;
libraryitem::libraryitem(string id, string title) : id(id), title(title) {
    if (id.empty() || title.empty())
     throw libraryexception("Book ID and title are needed.");
}
string libraryitem::getid() const { 
    return id;
 }
string libraryitem::gettitle() const { 
    return title; 
}
void libraryitem::settitle(string value) {
    if (value.empty()) 
    throw libraryexception("Title cannot be empty.");
    title = value;
}
