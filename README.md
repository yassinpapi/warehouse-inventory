# Warehouse inventory

C++ course project, ECE 2105, AASTMT.

## Build and run

    g++ -std=c++11 -Wall *.cpp -o warehouse
    ./warehouse

On Windows run `warehouse.exe`.

## Files

| File | Contents |
|---|---|
| `Types` | Structs, `enum class Category`, limits, date check, `operator<<` |
| `Input` | Validated input |
| `IndexList` | Class with `new[]`, copy constructor, destructor |
| `Inventory` | Binary file, search, sort |
| `Reports` | Category totals and low stock |
| `main.cpp` | Menu |

## Project requirements

| Requirement | Where |
|---|---|
| 3 structs, one nested, 1 enum class | `Item`, `Supplier`, `Date`, `Category` |
| References, overloading, default arguments | `readValue`, `find`, `sortItems`, `lowStockReport` |
| Search, multi-field sort, 2 summaries | `Inventory::find`, `sortItems`, `Reports.cpp` |
| Binary records, `seekg`/`seekp`, text export | `Inventory.cpp`, `exportFiles` |
| Input validation | `Input.cpp` (keyboard), `validRecord` and `validDate` (file) |

## Lectures used

| Lecture | Example in the code |
|---|---|
| 1-2 I/O and arithmetic | Menu, stock value |
| 3 Conditions | `switch`, `daysInMonth` |
| 4 Loops, functions, strings | `Input.cpp` |
| 5 Arrays | 2D totals table, selection sort |
| 6 Structs, enums, vector | `Types.h`, `Inventory` |
| 7 Files | `inventory.dat`, exports |
| 8 Classes | `Inventory`, `IndexList`, static `Inventory::changes` |

## Questions to prepare for the oral exam

**Why `char name[30]` and not `string`?** A `string` keeps its text elsewhere in memory, so `write` would not save the text.

**How is one record updated?** `seekp(index * sizeof(Item))` moves to it, then `write` replaces only that record.

**Why sort a copy?** `items[i]` must stay record `i` in the file.

**Why does remove only set `active = false`?** Records stay in place, so no rewrite of the file is needed.

**Why check records again in `add` and `update`?** The class protects its own data: whoever calls it, a bad record or a repeated ID is never saved.

**What if the file is damaged?** `load` checks the file size, every field and repeated IDs. If something is wrong, it stops loading and blocks changes, so the file is not made worse.

**What if two items have the same price when sorting?** `comesAfter` then compares their IDs, so the order is always the same.

**Why does `IndexList` have a copy constructor?** Without it, two objects would share one array and `delete[]` would run twice on it.
