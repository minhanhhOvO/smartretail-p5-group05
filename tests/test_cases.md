# Test Cases – P5 Similar Product Finder

## Summary Table

| Test Case ID | Scenario | Command (Input) | Expected Result | Actual Result | Status |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **TC01** | Run correctly on `data/sample` | `./bin/p5 data/sample P001` | Prints exact ranking order: `P005` (8 pts), `P002` (7 pts), `P003` (5 pts, OUT OF STOCK, drops to rank 3), `P008` (5), `P007` (5), `P006` (4), `P004` (4). Top 3 and `BEST SUBSTITUTE BY STORE` match Section 6 sample output. | Matches 100% of scores, ranking order, stock labels, and the drop note for `P003` compared to Section 6 sample output. | **PASS** |
| **TC02** | Strict boundary check `< 20%` price and `< 0.3` rating (`P040` vs `P001`) | `./bin/p5 data/full P001` | `P001` has price `3,590,000` and rating `4.7`. `P040` has price `4,308,000` (exact 20% diff = `718,000`) and rating `4.4` (exact `0.3` diff). Because strict `<` is used, `P040` only gets `category +4, brand +3` (`Sim = 7`), receiving neither price nor rating points. | `P040 Nike Pegasus 41 GTX` scores `Sim = 7`, `Stock = 5`, `Adj = +1`, `Final = 8` (no `+2` price or `+1` rating points awarded). | **PASS** |
| **TC03** | Tie-breaking when `P039` has the same rating (`4.7`) as `P001` | `./bin/p5 data/full P001` | At `S001`, `P005`, `P009`, `P010`, `P013`, `P039`, and `P040` all have `Final = 8` and `Sim = 7`. Tie-breaker sorts by `rating` descending: `P009` and `P039` (`4.7`) rank above `P010` (`4.6`), `P013` (`4.5`), `P040` (`4.4`), `P005` (`4.3`); between `P009` and `P039`, `P009` comes first by `product_id` ascending. | Output table and Top-K rank in exact order: `P009` (8 pts, 4.7) → `P039` (8 pts, 4.7) → `P010` (8 pts, 4.6) → `P013` (8 pts, 4.5) → `P040` (8 pts, 4.4) → `P005` (8 pts, 4.3). | **PASS** |
| **TC04** | Invalid records in `products.csv`, `inventory.csv`, and `data/edge/dirty` | `./bin/p5 data/full P001` and `./bin/p5 data/edge/dirty P001` | Skips malformed lines (negative price, missing columns, duplicate ID, rating outside `[0, 5]`, negative stock), prints warnings with line numbers to `cerr`, and continues execution without crashing. | Printed warnings to `cerr`:<br>- `products.csv: Line 42: contains invalid price`<br>- `products.csv: Line 43: is missing columns`<br>- `products.csv: Line 44: Product already existed`<br>- `products.csv: Line 45: contains invalid rating`<br>- `inventory.csv: Line 123: stock must be a non-negative integer -> skipped`<br>- `inventory.csv: Line 124: duplicate (store_id, product_id) -> skipped`<br>Program completed normally. | **PASS** |
| **TC05** | Empty dataset (`data/edge/empty`) | `./bin/p5 data/edge/empty P001` | Reads header-only CSV files (0 products), clearly reports that the queried `product_id` was not found, and exits cleanly with no crash. | Printed `Error: Query product not found: P001` to `cerr` and exited safely with non-zero status code. | **PASS** |
| **TC06** | Out of stock in current store but available elsewhere; missing stock entry | 1) `./bin/p5 data/full P001 S001 15`<br>2) Copy `data/full` to `data/test_nostock`, delete line `S001,P005,12` in `inventory.csv`, run `./bin/p5 data/test_nostock P001` | 1) `P003` is out of stock at `S001` (`Stock = 0`, `Adj = -5`), drops to rank 15, and displays `in stock at: S002, S003` plus the drop note.<br>2) `P005` with no stock entry at `S001` defaults to `Stock = 0`, `Adj = -5`, `Final = 2`. | 1) `P003` ranked 15th (`OUT OF STOCK - pre-order`), displayed `in stock at: S002, S003` and `Note: P003 is the most similar (10/10) but drops to rank 15 because it is out of stock.`<br>2) `P005` displayed `Stock = 0`, `Adj = -5`, `Final = 2 << OUT OF STOCK`. | **PASS** |
| **TC07** | Maximum price boundary (`price == max_price`) and invalid CLI parameters | 1) `./bin/p5 data/full P001 S001 3 3500000`<br>2) `./bin/p5 data/full P001 S001 3 abc`<br>3) `./bin/p5 data/full P001 S001 -2` | 1) Products priced at exactly `3,500,000` (`P018`, `P039`) are kept; more expensive products are excluded and the excluded count is printed.<br>2) & 3) Reports a clear error for invalid `max_price` or `K` and exits safely. | 1) `P039` (`3,500,000`) was retained and ranked #1 in Top 3; excluded product count was printed at the end of the report.<br>2) & 3) Printed `Error: Invalid max_price value: abc` / `Error: Invalid K value: -2` to `cerr` and exited cleanly. | **PASS** |

---

## Detailed Test Cases

### TC01 – Run Correctly on Sample Dataset (`data/sample`)
* **Input:**
  ```bash
  ./bin/p5 data/sample P001
  ```
* **Expected:**
  Displays query header `QUERY: P001 Nike Pegasus 41 (Running Shoes, Nike, 3,590,000, 4.7) @S001`, full comparison table of the 7 remaining products in exact score/tie-break order, `TOP 3 SIMILAR PRODUCTS` (`P005` 8 pts, `P002` 7 pts, `P003` 5 pts out of stock with rank-drop note), and `BEST SUBSTITUTE BY STORE` selecting `P005` for `S001`.
* **Actual:**
  Program output matched 100% of the scores, stock labels, drop note for `P003`, and store substitute recommendation in Section 6.

### TC02 – Strict Boundary Check (`< 20%` Price and `< 0.3` Rating)
* **Input:**
  ```bash
  ./bin/p5 data/full P001
  ```
* **Expected:**
  Comparing `P001` (`price = 3,590,000`, `rating = 4.7`) with `P040` (`price = 4,308,000`, `rating = 4.4`): price difference is exactly `20%` (`718,000 * 100 == 20 * 3,590,000`) and rating difference is exactly `0.3` (`|44 - 47| == 3`). Because scoring requires strict `<`, `P040` earns no points for price or rating (`Sim = 7`).
* **Actual:**
  `P040` scored `Sim = 7` (`category +4, brand +3`), `Stock = 5`, `Adj = +1`, `Final = 8`.

### TC03 – Tie-Breaking Order (`P039` with Same Rating as `P001`)
* **Input:**
  ```bash
  ./bin/p5 data/full P001
  ```
* **Expected:**
  When multiple products at `S001` share `Final = 8` and `Sim = 7`, `comesBefore` breaks ties by `ratingTenths` descending and then `productId` ascending. `P009` (`4.7`) and `P039` (`4.7`) rank ahead of `P010` (`4.6`), `P013` (`4.5`), `P040` (`4.4`), and `P005` (`4.3`).
* **Actual:**
  Both the full report table and Top-K output ordered the tied items as `P009` → `P039` → `P010` → `P013` → `P040` → `P005`.

### TC04 – Bad Data Handling (`products.csv`, `inventory.csv`, and `data/edge/dirty`)
* **Input:**
  ```bash
  ./bin/p5 data/full P001
  ./bin/p5 data/edge/dirty P001
  ```
* **Expected:**
  Malformed rows in CSV files (missing columns, empty fields, price `<= 0`, rating outside `0.0–5.0`, duplicate `product_id`, negative stock, or duplicate `(store_id, product_id)`) are skipped with line-numbered warnings printed to `cerr`, without crashing.
* **Actual:**
  Printed all 4 invalid line warnings for `products.csv` (lines 42–45) and 2 invalid line warnings for `inventory.csv` (lines 123–124) to `cerr`, then completed ranking on valid records.

### TC05 – Empty Data (`data/edge/empty`)
* **Input:**
  ```bash
  ./bin/p5 data/edge/empty P001
  ```
* **Expected:**
  When `products.csv` contains only the header row, the program safely reports that the queried product ID does not exist and terminates cleanly without memory errors.
* **Actual:**
  Printed `Error: Query product not found: P001` to `cerr` and exited cleanly with exit code `1`.

### TC06 – Out of Stock at Current Store & Missing Stock Record
* **Input:**
  ```bash
  ./bin/p5 data/full P001 S001 15
  # Plus a test copy of data/full with line "S001, P005,12" removed from inventory.csv:
  ./bin/p5 data/test_nostock P001
  ```
* **Expected:**
  `P003` (`Stock = 0` at `S001`) receives a `-5` adjustment, drops to rank 15, prints `in stock at: S002, S003`, and triggers the rank-drop note at the bottom of Top-15. When `P005`'s stock line for `S001` is removed, `stockOf` returns `-1` and treats stock as `0`.
* **Actual:**
  `P003` appeared at rank 15 (`OUT OF STOCK - pre-order`) with `in stock at: S002, S003` and `Note: P003 is the most similar (10/10) but drops to rank 15 because it is out of stock.`; `P005` evaluated with `Stock = 0`, `Adj = -5`, `Final = 2`.

### TC07 – Exact Maximum Price Filter & Invalid Command-Line Arguments
* **Input:**
  ```bash
  ./bin/p5 data/full P001 S001 3 3500000
  ./bin/p5 data/full P001 S001 3 abc
  ./bin/p5 data/full P001 S001 -2
  ```
* **Expected:**
  Filtering excludes only products with `price > maxPrice`, keeping items priced at exactly `3,500,000` (`P039`, `P018`) and printing the count of excluded products. Non-positive or non-numeric `K` / `max_price` arguments print a clear error message and abort cleanly.
* **Actual:**
  `P039` (`3,500,000`) remained in the candidate list and ranked #1 in Top 3, with the excluded count displayed at the end of the report. Passing `abc` or `-2` printed clear validation errors to `cerr` and exited with code `1`.
