# Adaptive Library Management System: SOLID Refactor (C++17)

A console library system for borrowing and returning books. It was **refactored around the five SOLID principles** and has a CMake/CTest suite of **34 automated checks**.

The work started from my own earlier version of the project. I reviewed it, fixed its correctness bugs (such as letting the wrong user return a book), and reorganized it so that responsibilities, dependencies and extension points are explicit.

## Features

- Add, list and search books and users (case-insensitive, partial match)
- Borrow and return books through transaction objects, with transaction history and unique transaction IDs
- **Ownership enforcement:** only the user who borrowed a book can return it
- **Safe persistence:** saves go to a temporary file, with a backup kept of the previous file. If a save fails, the in-memory state rolls back. A corrupt file is rejected without touching the loaded data.
- Clear errors through a custom `libraryexception`

## How SOLID is applied

| Principle | Where |
|---|---|
| **Single Responsibility** | `book` and `user` hold their own data and rules. `Library` manages the collections and loans. `FileManager` only does persistence. `LibraryService` coordinates a transaction plus the save. |
| **Open/Closed** | The abstract `transaction` base class is extended by `BorrowTransaction` and `ReturnTransaction` without being modified. |
| **Liskov Substitution** | `LibraryService::execute(transaction&)` takes any transaction subtype through a base reference. |
| **Interface Segregation** | Small interfaces: `searchable` (search only), `ILoanCatalog` (borrow and return only), `IRepository` (save and load only). |
| **Dependency Inversion** | Transactions depend on `ILoanCatalog`, not `Library`. `LibraryService` depends on `IRepository`, not `FileManager`. The tests inject an in-memory repository. |

```
libraryitem (abstract) ──► book ◄── searchable ──► user
transaction (abstract) ──► BorrowTransaction / ReturnTransaction ──uses──► ILoanCatalog ◄── Library
LibraryService ──uses──► Library + IRepository ◄── FileManager   (tests: MemoryRepository)
```

## Build, test and run

Requires CMake 3.16+ and a C++17 compiler (tested with GCC on Linux and on Windows).

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure   # 34 checks
./build/library_app                         # interactive menu
```

The test suite (`test_library.cpp`) covers borrowing and returning, wrong-user returns, double borrows and returns, missing books and users, duplicate IDs, case-insensitive and edge-case search, rollback when a save fails, the save/load round trip and corrupt-file handling.

On first run the app seeds a few sample books and users, then saves them to `library_data.txt`.

## Possible next steps

- Replace the fixed-size raw-pointer arrays with `std::vector<std::unique_ptr<...>>`
- Register transaction types, so a new one needs no changes in `LibraryService` (fully closed for modification)

---
Coursework for an Advanced Object-Oriented Programming course.
