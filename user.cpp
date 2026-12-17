#include "user.h"
#include "libraryexception.h"
#include <iostream>
#include <cctype>
using namespace std;
namespace { string lower(string s) {
    for (char& c : s)
     c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    return s;
} }
user::user(string id, string name, string email) : id(id), name(name), email(email) {
    if (id.empty() || name.empty() || email.empty())
     throw libraryexception("User fields cannot be empty.");
}
string user::getid() const { 
    return id;
 }
string user::getname() const {
     return name; 
    }
string user::getemail() const { 
    return email;
 }
void user::setname(string value) {
    if (value.empty()) 
    throw libraryexception("Name cannot be empty.");
    name = value;
}
void user::setemail(string value) {
    if (value.empty()) 
    throw libraryexception("Email cannot be empty.");
    email = value;
}
bool user::search(string keyword) const {
    return !keyword.empty() && (lower(name).find(lower(keyword)) != string::npos ||lower(email).find(lower(keyword)) != string::npos);
}
void user::displayinfo() const {
    cout << "User ID: " << id << '\n';
    cout << "Name: " << name << '\n';
    cout << "Email: " << email << '\n';
}
