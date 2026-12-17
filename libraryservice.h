#pragma once
#include "filemanager.h"
#include "transaction.h"
using namespace std;
class LibraryService {
    Library& library;
    IRepository& repository;  // DIP here: The service depends on IRepository rather than FileManager and I can also use a fake repository to use in automated tests.
public:
    LibraryService(Library& library, IRepository& repository) : library(library), repository(repository) {}
        // LSP implementing: This method should accept any transaction subclass through the base class reference.
    void execute(transaction& action);
    void save() {
         repository.save(library);
         }
    bool load() { 
        return repository.load(library);
     }
};
