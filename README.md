# Warehouse inventory

C++ course project, ECE 2105, AASTMT.

A console program that keeps the items of a warehouse. You can add, edit, remove, search and sort items, see reports, and export the data. Items are saved in a binary file, so they are still there the next time you run the program.

**Contents**

1. [How to run it](#1-how-to-run-it)
2. [How to use it](#2-how-to-use-it)
3. [How the program is organized](#3-how-the-program-is-organized)
4. [The code, file by file](#4-the-code-file-by-file)
5. [What happens when you edit an item](#5-what-happens-when-you-edit-an-item)
6. [Project requirements](#6-project-requirements)
7. [Studying as a team of three](#7-studying-as-a-team-of-three)
8. [Oral exam questions](#8-oral-exam-questions)
9. [Test before the presentation](#9-test-before-the-presentation)

## 1. How to run it

### Get a compiler (once)

Open a terminal and type `g++ --version`. If it prints a version, skip this step.

On Windows:

1. Install MSYS2 from <https://www.msys2.org>.
2. Open the **MSYS2 UCRT64** terminal and run `pacman -S mingw-w64-ucrt-x86_64-gcc`.
3. Add `C:\msys64\ucrt64\bin` to the Windows `Path`, then open a new terminal.

### Build and run

Open a terminal **in the project folder** (the one with `main.cpp`). In VS Code: File > Open Folder, then Terminal > New Terminal.

Windows:

    g++ -std=c++11 -Wall *.cpp -o warehouse.exe
    .\warehouse.exe

Linux or Mac:

    g++ -std=c++11 -Wall *.cpp -o warehouse
    ./warehouse

Build again after every change to the code.

### If something goes wrong

| Problem | Cause and fix |
|---|---|
| `g++` is not recognized | The compiler is not installed or not in the `Path`. See above. |
| `undefined reference to ...` | Only one file was compiled, for example by the VS Code Run button. Use `*.cpp`. |
| `cannot open output file warehouse.exe` | The program is still running. Exit it, then build again. |
| "An Application Control policy has blocked this file" | Windows Smart App Control blocks programs that are not signed. Use a computer that allows it, such as a lab computer. |
| My items are gone | `inventory.dat` is opened in the folder you run from. Always run from the project folder. |

## 2. How to use it

Type a number from the menu and press Enter.

| Choice | What it does |
|---|---|
| 1. Add item | Asks for the ID, name, category, quantity, price, supplier and date |
| 2. Edit item | Changes the quantity, the price, or all details except the ID |
| 3. Remove item | Hides the item. Its ID cannot be used again |
| 4. Search | By ID, by part of the name, or by category |
| 5. List (sorted) | By ID, name, quantity or price, ascending or descending |
| 6. Reports | Totals for each category, then items below a limit you choose |
| 7. Export | Writes `report.txt` and `inventory.csv` (opens in Excel) |
| 0. Exit | Shows how many changes were saved |

There is no Save option: every change is written to the file at once.

**Input rules**

| Field | Allowed |
|---|---|
| ID | 1 to 999999, not used before |
| Name, supplier name | 1 to 29 characters, no commas |
| Quantity | 0 to 1000000, whole number |
| Price | 0 to 1000000 |
| Phone | 1 to 15 characters: digits, with an optional `+` at the start |
| Date | A real date from 2000 to 2100 |

**Files the program creates**

| File | Contents |
|---|---|
| `inventory.dat` | The saved items (binary). Delete it to start with an empty warehouse |
| `report.txt` | Table of items, category totals, low stock (fewer than 5 units) |
| `inventory.csv` | One line for each item |

Git ignores these files, so each teammate has their own data.

## 3. How the program is organized

    main.cpp  (menu)
       |
       +-- Input      asks the user until the value is valid
       +-- Inventory  keeps the items in memory and in inventory.dat
       +-- Reports    calculates totals and low stock
       |
    Types      the structs, used by every file above
    IndexList  a list of positions, used by Inventory and Reports

Each `.h` file says what exists. The `.cpp` file with the same name contains the code.

**The most important idea:** `items[i]` in memory is always record number `i` in `inventory.dat`. So when we know the position of an item in the vector, we also know where it is in the file.

    vector items:     items[0]    items[1]    items[2]
    inventory.dat:    record 0    record 1    record 2
    starts at byte:   0           120         240

With our compiler `sizeof(Item)` is 120 bytes. The code uses `sizeof`, never the number 120.

## 4. The code, file by file

### Types: the data

| Name | What it is |
|---|---|
| `Category` | `enum class`: Electronics, Tools, Food, Other |
| `Date` | Struct: day, month, year |
| `Supplier` | Struct: name, phone |
| `Item` | Struct: one record. It contains a `Supplier` and a `Date` (nested structs) |
| `MAX_ID`, `MAX_PRICE`, ... | Limits, written once and used for both the keyboard and the file |
| `categoryName` | Turns a `Category` into text |
| `daysInMonth`, `validDate` | Check dates, including leap years |
| `operator<<` | Lets us write `cout << item` |

### Input: reading from the keyboard

Every reader repeats the question until the answer is valid. It returns `false` only when the input has ended.

| Function | What it does |
|---|---|
| `readValue` | Reads a number between two limits. Overloaded: one version for `int`, one for `double` |
| `restIsBlank` | Reads the rest of the line, so `5 abc` is rejected and the next `getline` starts on a new line |
| `trim` | Removes spaces at the start and end |
| `readText` | Reads a line and copies it into a `char` array |
| `readPhone`, `readCategory`, `readDate` | Use the functions above and add their own rules |

When the user types letters instead of a number, `cin` goes into the fail state. `cin.clear()` resets it and `cin.ignore(1000, '\n')` throws the bad text away. Without them the loop would never end.

### IndexList: a list of positions

A small class that stores `int` positions in dynamic memory. A search returns an `IndexList` with the positions of the items it found.

- The constructor takes memory with `new int[]`.
- The destructor gives it back with `delete[]`.
- The copy constructor gives each copy its own array.
- `add` ignores new values when the list is full, so it never writes outside the array.

### Inventory: the main class

| Member | What it does |
|---|---|
| `items` (private) | All records, including removed ones |
| `writable` (private) | Becomes `false` if the file is damaged. Then nothing can be changed |
| `load` | Reads all records when the program starts, and checks each one |
| `add` | Writes a record at the end of the file (`ios::app`), then adds it to `items` |
| `update` | Replaces one record in the file, then in `items` |
| `writeRecord` (private) | Goes to a record with `seekp` and writes it |
| `readFromDisk` | Goes to a record with `seekg` and reads it |
| `find` | Linear search. Overloaded: by ID, by name, by category |
| `changes` (static) | Number of changes saved in this run |

Functions in the same file, outside the class:

| Function | What it does |
|---|---|
| `validRecord` | Checks a record before saving it and after reading it |
| `activeItems` | Returns a copy without the removed items |
| `comesAfter` | Decides which of two items comes later. Equal values are ordered by ID |
| `sortItems` | Selection sort |
| `printTable` | Prints items to the screen or to a file |

**How the sort works:** each pass finds the item that belongs last and swaps it into the last unsorted place. Then the unsorted part becomes one item shorter. For descending order, the two items are given to `comesAfter` the other way round.

### Reports: the calculations

- `categoryReport` fills a 2D array with one row for each category and three columns: items, units, value (quantity x price). Then it prints the total value.
- `lowStockReport` lists the items with fewer units than `limit`. The default limit is 5.

Both take an `ostream&`, so the same function can print to `cout` or to a file.

### main.cpp: the menu

`main` loads the file, then repeats the menu until the user chooses 0. Each choice calls one function: `addItem`, `editItem`, `removeItem`, `searchItems`, `listSorted`, `showReports` or `exportFiles`.

## 5. What happens when you edit an item

Being able to explain this example covers a large part of the project.

1. `editItem` calls `chooseItem`, which reads an ID.
2. `Inventory::find(id)` checks the items one by one and returns the position, for example 2.
3. `editItem` makes a **copy** of the item and changes the copy.
4. `saveChange` calls `inv.update(2, item)`.
5. `update` checks that the file is not damaged, the position exists, the record is valid and the ID is the same.
6. `writeRecord` moves to byte `2 * sizeof(Item)` with `seekp` and writes only that record.
7. Only if the write worked, `items[2]` changes in memory. So memory and file stay the same.

## 6. Project requirements

| Requirement | Where |
|---|---|
| At least 3 structs, one nested, 1 `enum class` | `Date`, `Supplier`, `Item`; `Category`, `SortField` |
| Passing by `&` and `const &` | `readDate(Date& d)`, `printTable(ostream& out, const vector<Item>& v)` |
| Function overloading | `readValue`, `Inventory::find` |
| Default arguments | `lowStockReport` (used in `exportFiles`), `sortItems` |
| Linear search | `Inventory::find` |
| Sorting by several fields | `sortItems` with `SortField` |
| At least 2 summaries | `categoryReport`, `lowStockReport` |
| Binary file with fixed-size records | `Item` has `char[]` fields, `inventory.dat` |
| Random access | `writeRecord` (`seekp`), `readFromDisk` (`seekg`) |
| Text export | `exportFiles` |
| Input validation | `Input.cpp` for the keyboard, `validRecord` and `load` for the file |

| Lecture | Example in the code |
|---|---|
| 1-2 I/O and arithmetic | Menu, stock value |
| 3 Conditions | `switch`, `daysInMonth` |
| 4 Loops, functions, strings | `Input.cpp` |
| 5 Arrays | 2D totals table, linear search, selection sort |
| 6 Structs, enums, vector | `Types.h`, `items` |
| 7 Files | `inventory.dat`, exports |
| 8 Classes | `Inventory`, `IndexList`, static `Inventory::changes` |

Lecture 9 is not needed and not used.

## 7. Studying as a team of three

> **A group of three needs the TA's permission before the group is final.** Ask now if you have not.

Each person can prepare one part first and then teach it to the other two:

| Person | Files | Main topics |
|---|---|---|
| 1 | `Types`, `Input` | Structs, `enum class`, validation, `cin.clear` and `cin.ignore`, overloading |
| 2 | `Inventory` | Class design, binary file, `seekg` and `seekp`, search, sort |
| 3 | `IndexList`, `Reports`, `main.cpp` | `new[]` and `delete[]`, copy constructor, 2D array, exports |

This only divides the studying. In the exam **each student can be asked about any part**, so everyone must be able to explain all of it, especially section 5. Printing and the look of the menu are not examined.

## 8. Oral exam questions

### Data

**Why `char name[30]` and not `string`?** A `string` keeps its text elsewhere in memory, so `write` would save an address and not the text. With `char` arrays the text is inside the record and all records have the same size.

**Why `sizeof(Item)` and not a number?** The compiler adds unused bytes (padding) between members. `sizeof` includes them.

**Why `enum class`?** Names are clearer than numbers, and it does not turn into an `int` by itself. We write the cast, as in `(int)item.category`.

**Why is `Item` a struct but `Inventory` a class?** `Item` is simple data. `Inventory` has private data to protect: memory and file must always match.

### Files

**How is one record updated?** `seekp(index * sizeof(Item))` moves to it, then `write` replaces only that record.

**Why does `writeRecord` open the file with `ios::in | ios::out`?** With `ios::out` alone the old file would be emptied.

**Why does remove only set `active = false`?** The other records keep their positions, so the file does not have to be rewritten.

**What if the file is damaged?** `load` checks the file size, the values in each record and repeated IDs. If something is wrong, it shows a warning and blocks changes, so the file is not made worse.

### Class design

**Why check records again in `add` and `update`?** The class protects its own data. Whoever calls it, a bad record or a repeated ID is not saved.

**Why does `find` return -1?** -1 can never be a position, so it means "not found".

**Why does `IndexList` have a copy constructor?** Without it, two objects would share one array and `delete[]` would run twice on it.

**Why must we not use `=` between two `IndexList` objects?** We wrote a copy constructor but no assignment operator. `=` would copy only the address, and the same problem would come back.

**Why is `changes` static?** It is one counter shared by the whole class, so we use it as `Inventory::changes`.

**What does `const` after a function mean?** The function does not change the object, as in `find(int id) const`.

### Algorithms

**Why sort a copy?** `items[i]` must stay record `i` in the file.

**What if two items have the same price when sorting?** `comesAfter` compares their IDs, so the order is always the same.

**How fast are the search and the sort?** The search looks at up to `n` items. Selection sort makes about `n * n / 2` comparisons. This is fine for a small warehouse, but slow for a very large one.

## 9. Test before the presentation

Do this on the computer you will present with:

1. Build the program and add an item. Try a name of only spaces, `abc` as the quantity, and 30 February. Each one must be refused with a message.
2. Give the item the price `123456.78`.
3. Add two more items, then list them by price in both orders.
4. Edit one item, exit, run the program again, and search for it by ID. The change must still be there.
5. Remove an item. It must disappear from the list, and its ID must be refused for a new item.
6. Export, and check that `inventory.csv` shows `123456.78`.
