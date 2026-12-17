#pragma once
#include "library.h"
using namespace std;
// implementing SRP: storage is isolated; the service depends on this small abstraction.
// ISP here: This interface will provide only the storage operations needed by the service, keeping persistence separate from other features.
class IRepository {
public:
    virtual ~IRepository() = default;
    virtual void save(const Library& library) = 0;
    virtual bool load(Library& library) = 0;
};
class FileManager : public IRepository {
    string filename;
public:
    explicit FileManager(string filename = "library_data.txt") : filename(filename) {}
    void save(const Library& library) override;
    bool load(Library& library) override;
};
