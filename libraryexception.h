#pragma once
#include <stdexcept>
#include <string>
using namespace std;
class libraryexception : public runtime_error {
public:
    explicit libraryexception(const string& message) : runtime_error(message) {}
    string getmessage() const { 
        return what(); 
    }
};
