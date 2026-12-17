#pragma once
#include <string>
using namespace std;
// ISP here : This small interface will have only the searching operation.
class searchable {
public:
    virtual ~searchable() = default;
    virtual bool search(string keyword) const = 0;
};
