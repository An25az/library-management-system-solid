#pragma once
#include <string>
using namespace std;
class libraryitem {
    string id, title;
public:
    libraryitem(string id, string title);
    virtual ~libraryitem() = default;
    string getid() const;
    string gettitle() const;
    void settitle(string title);
    virtual void displayinfo() const = 0;
};
