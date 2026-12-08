# SmartRetail P5 – Similar Product Finder - Group 5

## 1. Group Members

| Name | GitHub username | Role |
|-|-|-|
| Đặng Hoàng Minh Anh | @minhanhhOvO | Leader |
| Phan Công Tấn Đạt | @phancongtandat | Member |
| Nguyễn Minh Hùng | @HungNguyen12101 | Member |
| Đặng Anh Khôi | @TonyDang08 | Member |

Lecturer: Dr. Lê Văn Thể - @vvvanthe

## 2. Problem specification
Find products similar to the one a customer likes, taking in-store stock into account, and print the Top-K.

- **Input:** `products.csv`, `inventory.csv`, and the command `p5 <data_folder> <product_id> [store_id] [K] [max_price] [--brand <brand>] [--export <file.csv>]`. Defaults: `store_id = S001`, `K = 3`, no max price.
- **Processing:**
  - Skip invalid CSV lines with a warning and the line number on `cerr`.
  - Report a clear error (exit code 1) for a missing file, an unknown `product_id`, or an invalid argument (`K` and `max_price` must be positive integers).
  - Filter by max price (more expensive products are excluded and counted) and by `--brand`.
  - Score every other product: category +4, brand +3, price difference < 20% of the queried price +2, rating difference < 0.3 +1 (maximum 10). Then add the stock adjustment: stock 0 gives −5, 1–2 gives 0, 3 or more gives +1.
  - Sort by final score, then similarity, then rating (all descending), then `product_id` (ascending).
- **Output:**
  - `QUERY` line and the full table (Sim, Stock, Adj, Final), with out-of-stock products marked;
  - an `Excluded` line when a max price is given;
  - Top-K with stock labels and reasons; for out-of-stock products, the other stores that have them; a note if the most similar product drops in rank because it is out of stock;
  - `BEST SUBSTITUTE BY STORE`;
  - with `--export`, the Top-K is also written to a CSV file (`rank,store_id,product_id,sim,stock,final`).


## 3. Build and Run

### 3.1 Build the program

```bash
mkdir -p bin
g++ -std=c++17 -Wall -Wextra src/main.cpp -o bin/p5
```

### 3.2 Run with datasets

```bash
./bin/p5 data/sample P001
./bin/p5 data/full P001
./bin/p5 data/edge/dirty P001
./bin/p5 data/edge/empty P001
```

### 3.3 Test Cases

**TC01** 
```bash
./bin/p5 data/sample P001
```

**TC02** 
```bash
./bin/p5 data/full P001
```

**TC03**
```bash
./bin/p5 data/full P001
```

**TC04** 
```bash
./bin/p5 data/full P001
./bin/p5 data/edge/dirty P001
```

**TC05**
```bash
./bin/p5 data/edge/empty P001
```

**TC06**
```bash
./bin/p5 data/full P001 S001 15
./bin/p5 data/test_nostock P001
```

**TC07**
```bash
./bin/p5 data/full P001 S001 3 3500000
./bin/p5 data/full P001 S001 3 abc
./bin/p5 data/full P001 S001 -2
```

## 4. Assumptions and limitations
- Line numbers in warnings count the header as line 1. A blank line is skipped in `inventory.csv` but reported in `products.csv`.
- Invalid lines are skipped with a warning:
  - `products.csv`: wrong number of columns, empty fields, price not a positive integer (0 is rejected too), rating outside 0–5, duplicate id.
  - `inventory.csv`: wrong number of columns, empty id, stock that is not a non-negative integer (negative or text, at most 9 digits), duplicate (store_id, product_id).
- Duplicate keys: the first valid line is kept.
- A product with no stock line in the current store has `stock = 0`. An unknown `store_id` gives every product `stock = 0` (no error).
- Rating is stored as integer tenths (`4.7` becomes `47`); text such as `4` is read as `4.0`. The 20% price rule uses cross-multiplication, so `double` is never compared at the scoring boundaries.
- Boundaries are strict `<`. A product priced exactly at the max price is kept.
- `--brand` is an exact, case-sensitive match. `Excluded` counts every product above the max price, whatever its brand.
- If `K` is larger than the number of products, all of them are printed.
- `--export` overwrites an existing file. If it cannot be opened, an error is printed (after the report) and the exit code is 1.
- A `product_id` in `inventory.csv` that is not in `products.csv` (e.g. `S002,P999,5` in `data/full`) is not an error. It is loaded but ignored in ranking, because stock is only looked up for products in `products.csv`. A store that appears only in such lines still gets a row in `BEST SUBSTITUTE BY STORE`.
- Fields contain no commas (quoted fields are not supported).

## 5. What this project does NOT do
- P5 only reads stock for ranking. It does not classify stock alerts and does not compute orders.
- It does not modify `products.csv` or `inventory.csv`.
- It reads only `products.csv` and `inventory.csv`, no files of other projects.
- Only techniques from sessions 1–7: no classes, pointers (except `argv`), `new/delete`, inheritance, `map/set`, exceptions, templates, lambdas or `std::sort`.

## 6. Task assignment table
| ID | Task | Function / file | Assignee | Reviewer | Flowchart | PR |
|-|-|-|-|-|-|-|
| T01 | struct and change rating | `Product`, `StockItem`, `Match`, `toTenths()` | Khôi | Hùng | yes | [#11](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/11), [#12(fix)](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/12) |
| T02 | Read products.csv and check error | `loadProducts()`, `toTenths` | Hùng | Đạt | yes | [#14](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/14) |
| T03 | Read inventory.csv and check error | `loadInventory()`, `checkInventoryLine()`, `parseQuantity()`, `hasInventoryEntry()` | Anh | Hùng | yes | [#15](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/15) [#17(fix)](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/17) [#22(fix)](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/22) |
| T04 | Search functions, find query product, look up stock | `findProduct()`, `stockOf()` | Đạt | Hùng | yes | [#23](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/23) |
| T05 | Sort products by id | `sortProductsById()` | Hùng | Anh | yes | [#18](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/18), [#20(fix)](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/20) |
| T06 | Compare and sort matches | `comesBefore()`, `sortMatches()` | Hùng | Anh | yes | [#26](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/26) |
| T07 | Similarity score and reasons | `similarity()` **(hàm lõi)** | Đạt | Khôi | yes | [#13](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/13) |
| T08 | Stock adjustment and other stores | `availabilityAdjustment()`, `availableElsewhere()` | Anh | Đạt | yes | [#24](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/24) |
| T09 | Filter, score, rank | `rankMatches()` | Khôi | Đạt | yes | [#28](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/28) |
| T10 | Print full table | `printReport()`, `formatPrice` | Khôi | Anh | yes | [#31](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/31) |
| T11 | Print Top-K | `printTopK()`, `printDropNote()`, `printOtherStores` | Anh | Khôi | yes | [#30](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/30) |
| T12 | Best substitute by store | `printBestSubstitutes()`, `hasStore()` | Anh | Hùng | yes | [#32](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/32) |
| T13 | Command-line arguments and main flow | `main()`, `parsePositiveInt`, `parsePositiveLongLong`, `printUsage`, `parseArguments` | Đạt | Khôi | yes | [#33](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/33) [#37(fix)](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/37) |
| T14 | (Optional) Export Top-K to CSV | `--export` | Hùng | Anh | yes | [#38](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/38) |
| T15 | Repo skeleton | `.gitignore`, `.github/pull_request_template.md`, `data/` | Hùng | Anh | not needed | [#2](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/2) |
| T16 | Task assignment table | `README.md` | Anh | Hùng | not needed | [#3](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/3) [#8(fix)](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/8) |
| T17 | Test cases table | `tests/test_cases.md` | Khôi | Hùng | not needed | [#35](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/35) |
| T18 | Expected outputs and test script | `tests/expected/`, `tests/run_tests.sh` | Anh | Khôi | not needed | [#36](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/36) |
| T19 | Architecture | `docs/architecture.md` | Hùng | Khôi | not needed | [#19](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/19), [#39](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/39), [#43](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/43)(fix) |
| T20 | Slides | `docs/slides.pdf` | Đạt | Anh | not needed | [#44](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/44) |
| T21 | Setup GitHub repo | GitHub Settings | Anh | - | not needed | - |
| T22 | Final checklist and tag final | `git tag final` | Anh | - | not needed | - |
| T23 | Complete README sections & final AI declaration | `README.md` | Anh | Đạt | not needed | [#10](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/10) [#40(fix)](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/40) | 

## 7. AI declaration & References

| Part of the project | Tool | Used for |
|-|-|-|
| T01 | ChatGPT | Ask: Checking code and pseudocode? |
| T02 | Claude | Check flowchart and pseudocode, write code for testing, code for dividing line into columns |
| T03 | Claude | Checking code and pseudocode? Ask: Inline helper functions into `loadInventory()` or keep them separate?, provide a temporary main() to test the input |
| T05 | Claude | Check for error |
| T06 | Claude | Check for error, suggestion for comesBefore and code for testing |
| T07 | Gemini | Check logic, pseudocode, flowchart, and detect errors in PRs |
| T08 | Claude | Check for error in code, pseudocode and flowchart, Provided a temporary main() to test the input |
| T09 | ChatGPT | Double Checking |
| T10 | ChatGPT | Previewing and checking errors |
| T11 | Claude | Check error in code, pseudocode and flowchart, Provided a temporary main() to test the input |
| T12 | Claude | Check error in code, pseudocode and flowchart, Provided a temporary main() to test the input |
| T13 | Gemini | Check flowchart/pseudocode consistency, suggest CLI parsing & main() structure, and verify integration with T01–T12 |
| T14 | Claude | The main and int shown part of the code |
| T15 | ChatGPT | Ask: Empty folders didn't get added? |
| T16 | Claude | List and distribute tasks equally among members |
| T17 | Gemini | Double-checking 7 test cases, display table formatting |
| T18 | Claude | Write the run_tests.sh script to test the expected outputs |
| T19 | Claude | Ask for a general template to work with, Section 5 of the file |
| T20 | ChatGPT, Gemini | ChatGPT: English wording, source cross-references and slide design; Gemini: review slide content and consistency with code & README |
### References

- Project assignment: P5 - Similar Product Finder (MiiN-SmartRetail), Fundamentals of Programming (C++).
- Course lecture slides, Fundamentals of Programming, Sessions 1-7.
- Gaddis, T. *Starting Out with C++: From Control Structures through Objects*. Pearson.
