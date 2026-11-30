## Task
T03: Read Inventory.csv and check error
## What
Implemented loadInventory() to read and validate inventory records. Invalid rows are skipped with error messages. Uses splitInventoryLine() to parse CSV lines.
## Requirement in the brief
Read inventory.csv, validate records, and skip invalid rows
## Checks
- [x] Flowchart + pseudocode in `docs/flowcharts/Txx-...md`, matching the code (code tasks)
- [x] Task assignment table in README updated
- [x] Builds with `-Wall -Wextra`, no warnings
- [x] `data/sample` output matches expected
- [x] Ran `data/full` / `data/edge` (paste the commands and results below)
- [ ] Updated `tests/test_cases.md` if there are new tests
## Test input
```cpp
int main() {
    string files[] = {
        "data/edge/dirty/inventory.csv",
        "data/edge/empty/inventory.csv",
        "data/full/inventory.csv",
        "data/sample/inventory.csv"
    };

    for (int i = 0; i < 4; i++) {
        vector<StockItem> inventory;
        bool success = loadInventory(files[i], inventory);

        if (success) {
            cout << "Load successful!" << endl;
            cout << "Valid records: " << inventory.size() << endl;
        } else {
            cout << "Load failed!" << endl;
        }
    }
    return 0;
}
```

## Test output
```text
data/edge/dirty/inventory.csv
Load successful! Valid records: 1

data/edge/empty/inventory.csv
Load successful! Valid records: 0

data/full/inventory.csv
Load successful! Valid records: 121

data/sample/inventory.csv
Load successful! Valid records: 8
```

## AI tools / references
Claude: Checking code and pseudocode, Ask: Why we need function splitInventoryLine?