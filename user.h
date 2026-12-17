#pragma once
#include <string>
#include "searchable.h"
using namespace std;
class user : public searchable {
    string id;
    string name;
    string email;
public:
    user(string id, string name, string email);
    string getid() const;
    string getname() const;
    string getemail() const;
    void setname(string name);
    void setemail(string email);
    bool search(string keyword) const override;
    void displayinfo() const;
};
