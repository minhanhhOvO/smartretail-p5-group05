# SmartRetail P5 – Similar Product Finder - Group 5

## 1. Group Members

| Name | GitHub username | Role |
|-|-|-|
| Đặng Hoàng Minh Anh | minhanhhOvO | Leader |
| Phan Công Tấn Đạt | phancongtandat | Member |
| Nguyễn Minh Hùng | HungNguyen12101 | Member |
| Đặng Anh Khôi | TonyDang08 | Member |

Lecturer: Lê Văn Thể - vvvanthe

## 2. Problem specification
Find products similar to the one a customer likes, taking in-store stock into account, and print the Top-K.

- **Input:** `products.csv`, `inventory.csv`, and `p5 <data_folder> <product_id> [store_id] [K] [max_price] [--brand <brand>] [--export <file.csv>]`.
- **Processing:** skip invalid lines with a warning and line number on `cerr`; report a clear error for bad arguments or a missing file; filter by max price and `--brand`; score similarity (category +4, brand +3, price within 20% +2, rating within 0.3 +1); adjust by stock (0 gives −5, 1–2 gives 0, 3 or more gives +1); sort by final score, then similarity, rating and `product_id`.
- **Output:** `QUERY` line, full table, Top-K with reasons and stock labels (other stores with stock for out-of-stock items), rank-drop note, `BEST SUBSTITUTE BY STORE`, and the number of products excluded by max price. Optional `--export` writes the Top-K to CSV.

## 3. Build and run
```bash
mkdir -p bin
g++ -std=c++17 -Wall -Wextra src/main.cpp -o bin/p5
./bin/p5 data/sample P001
./bin/p5 data/full P001 S002 3 4000000
```
## 4. Assumptions and limitations
- A product with no stock line in the current store is treated as `stock = 0`.
- Rating is stored as integer tenths and the 20% price rule uses cross-multiplication, so `double` is never compared at the boundaries.
- Boundaries are strict `<`; a product priced exactly at the max price is kept.
- Duplicate keys: the first line is kept.
- `--brand` is an exact, case-sensitive match.

## 5. What this project does NOT do

- P5 only reads stock for ranking. It does not classify stock alerts and does not compute orders.
- It does not modify `products.csv` or `inventory.csv`.
- It does not read any CSV file other than `products.csv` and `inventory.csv`.
- **Unknown `product_id` in `inventory.csv`:** a line such as `S002,P999,5` (in `data/full`) is not an error. `loadInventory` only validates the line format, so it is loaded, but it never affects ranking because stock is only looked up for products in `products.csv`.
- It does not use classes, pointers, `new/delete`, inheritance, `map/set`, exceptions, templates, lambdas or `std::sort`.

## 6. Task assignment table
| ID | Task | Function / file | Assignee | Reviewer | Flowchart | PR |
|-|-|-|-|-|-|-|
| T01 | struct and change rating | `Product`, `StockItem`, `Match`, `toTenths()` | Khôi | Hùng | yes | [#11](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/11), [#12(fix)](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/12) |
| T02 | Read products.csv and check error | `loadProducts()` | Hùng | Đạt | yes | [#14](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/14) |
| T03 | Read inventory.csv and check error | `loadInventory()`, `checkInventoryLine()`, `parseQuantity()`, `hasInventoryEntry()` | Anh | Hùng | yes | [#15](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/15) [#17(fix)](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/17) [#22(fix)](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/22) |
| T04 | Search functions, find query product, look up stock | `findProduct()`, `stockOf()` | Đạt | Hùng | yes | [#23](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/23) |
| T05 | Sort products by id | `sortProductsById()` | Hùng | Anh | yes | [#18](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/18), [#20(fix)](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/20) |
| T06 | Compare and sort matches | `comesBefore()`, `sortMatches()` | Hùng | Anh | yes | [#26](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/26) |
| T07 | Similarity score and reasons | `similarity()` **(hàm lõi)** | Đạt | Khôi | yes | [#13](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/13) |
| T08 | Stock adjustment and other stores | `availabilityAdjustment()`, `availableElsewhere()` | Anh | Đạt | yes | [#24](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/24) |
| T09 | Filter, score, rank | `rankMatches()` | Khôi | Đạt | yes | [#28](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/28) |
| T10 | Print full table | `printReport()` | Khôi | Anh | yes | [#31](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/31) |
| T11 | Print Top-K | `printTopK()`, `printDropNote()`, `printOtherStores` | Anh | Khôi | yes | [#30](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/30) |
| T12 | Best substitute by store | `printBestSubstitutes()`, `hasStore()` | Anh | Hùng | yes | [#32](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/32) |
| T13 | Command-line arguments and main flow | `main()` | Đạt | Khôi | yes | # |
| T14 | (Optional) Export Top-K to CSV | `--export` | Hùng | Anh | yes | [#38](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/38) |
| T15 | Repo skeleton | `.gitignore`, `.github/pull_request_template.md`, `data/` | Hùng | Anh | not needed | #2 |
| T16 | Task assignment table | `README.md` | Anh | Hùng | not needed | [#3](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/3) [#8(fix)](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/8) |
| T17 | Test cases table | `tests/test_cases.md` | Khôi | Đạt | not needed | [#35](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/35) |
| T18 | Expected outputs and test script | `tests/expected/`, `tests/run_tests.sh` | Anh | Hùng | not needed | [#36](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/3) [#8(fix)](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/36) |
| T19 | Architecture | `docs/architecture.md` | Hùng | Khôi | not needed | [#19](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/19), [#39](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/39) |
| T20 | Slides | `docs/slides.pdf` | Đạt | Anh | not needed | # |
| T21 | Setup GitHub repo | GitHub Settings | Anh | - | not needed | - |
| T22 | Final checklist and tag final | `git tag final` | Anh | - | not needed | - |
| T23 | Complete README sections & final AI declaration | `README.md` | Anh | Đạt | not needed | [#10](https://github.com/minhanhhOvO/smartretail-p5-group05/pull/10) | 

## 7. AI declaration & References

| Tool | Used for | Part of the project |
|-|-|-|
| Claude | List and distribute tasks equally among members | T16: Task assignment table |
| ChatGPT | Ask: Empty folders didn't get added? | T15: Repo Skeleton |
| ChatGPT | Ask: Checking code and pseudocode? | T01: Checking code & Psuedocode |
| Claude | Check flowchart and pseudocode, write code for testing, code for dividing line into columns | T02: loadProducts|
| Gemini | Check logic, pseudocode, flowchart, and detect errors in PRs | T07: similarity() & T02 review |
| Claude | Checking code and pseudocode? Ask: Inline helper functions into `loadInventory()` or keep them separate?, provide a temporary main() to test the input| T03: read Inventory.csv and check error |
| Claude | Ask for a general template to work with, Section 5 of the file | T19: Architecture |
| Claude | Check for error | T05: Sort products by id |
| Claude | Check for error, suggestion for comesBefore and code for testing | T06: comesBefore and sortMatches |
| Claude | Check error in code, pseudocode and flowchart, Provided a temporary main() to test the input| T08: Stock adjutsment and other stores |
|Claude | Check for error | T05: Sort products by id |
| Claude | Check error in code, pseudocode and flowchart, Provided a temporary main() to test the input| T11: printTopK |
| ChatGPT | Previewing and checking errors | T10: Check C++ code and flowchart |
| Claude | Check error in code, pseudocode and flowchart, Provided a temporary main() to test the input| T08: Stock adjustment and other stores |
| ChatGPT| Double Checking| T09: Checking pseudo code and error in C++ code|
| Claude | Check error in code, pseudocode and flowchart, Provided a temporary main() to test the input| T12: printBestSubstitute |
| Gemini | Double-checking 7 test cases, display table formatting| T17: Test_cases |
| Claude | Write the run_tests.sh script to test the expected outputs| T18: Expected outputs and test script |
| Claude | The main and int shown part of the code | T14: Export Top K |
### References

- Project assignment: P5 - Similar Product Finder (MiiN-SmartRetail), Fundamentals of Programming (C++).
- Course lecture slides, Fundamentals of Programming, Sessions 1-7.
- Gaddis, T. *Starting Out with C++: From Control Structures through Objects*. Pearson.
