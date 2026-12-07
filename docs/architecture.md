# Architecture
(This file isn't finished and will get updated as the project progresses)
## 1. Overall program flow
![Overall program flow](flowcharts/T19-Overall-program-flow.drawio.png)
## 2. Flowchart and pseudocode for core function
[T07: Similarity flowchart and pseudocode](flowcharts/T07-similarity.md)
## 3.Function diagram and data
```
main
├──parseArguments
|  └──parsePositiveInt
|  └──parsePositiveLongLong
├──loadProducts  
|  └──toTenths
├──sortProductsById
├──loadInventory
|  └──splitInventoryLine
|  └──checkInventoryLine
|     └──parseQuantity
|     └──hasInventoryEntry
├──findProduct
├──rankMatches
|  └──similarity
|  └──stockOf
|  └──availabilityAdjustment
|  └──sortMatches
|     └──comesBefore
├──printReport
|     └──formatPrice
├──printTopK
|     └──printOtherStores
|     └──printDropNote
├──printBestSubstitutes
|     └──hasStore
|     └──rankMatches
└──exportTopK             (optional)
```
| struct | Fields | Used at |
| - | - | - |
| `Product` | `id, name, category, brand, price, ratingTenths` | `loadProducts`, `sortProductsById`, `similarity`, `findProduct`, `rankMatches`, `printReport`, `printBestSubstitutes`, `main` |
| `StockItem ` | `productId, quantity, store` | `loadInventory`, `checkInventoryLine`, `hasInventoryEntry`, `stockOf`, `availableElsewhere`, `rankMatches`, `printOtherStores`, `printTopK`, `printBestSubstitutes`, `main` |
| `Match` | `product, productId, name, sim, stock, adj, finalScore, reasons` | `comesBefore`, `sortMatches`, `rankMatches`, `printReport`, `printDropNote`, `printTopK`, `printBestSubstitutes`, `exportTopK`, `main` |
| `Options` | `folder, productId, storeId, k, hasMaxPrice, maxPrice, brand, exportRequested, exportPath` | `parseArguments`, `main` |
## 4. Input/Output data
**Input data:** `products.csv`, `inventory.csv`, Command line `p5 <data_folder> <product_id> [store_id] [K] [max_price] [--brand <brand>]
[--export <file.csv>]`  
**Output data:** `QUERY` line, full table, Top-K with reasons and stock labels (other stores with stock for out-of-stock items), rank-drop note, `BEST SUBSTITUTE BY STORE`, and the number of products excluded by max price. Optional `--export` writes the Top-K to CSV.  
**What this project does NOT do:** 
- P5 only reads stock for ranking. The program does not classify stock alerts and does not compute orders.
- It does not modify `products.csv` or `inventory.csv`
- It does not read any CSV file other than `products.csv` and `inventory.csv`
- It does not use classes, pointers, `new/delete`, inheritance, `map/set`, exceptions, templates, lambdas or `std::sort`
## 5. Algorithm
Sorting, searching
| Task | Algorithm | Function | Why |
| - | - | - | - |
| T05: Sort products by id | Bubble sort | `sortProductsById(products)` | `findProduct` use binary search which needs a sorted vector |
| T06: Compare and sort matches | Bubble sort | `sortMatches(matches)` | Sort scored products in order:Final score descending, similarity descending, rating descending, product id ascending |
| T04: Find query products | Binary search, recursive | `findProduct(products, id, left, right)`|Find the scored product using product id given on the command line |
| T04: Look up stock | Linear search | `stockOf(inventory, store, productId)` | Looks up how much stock a product has in a store |
| T02/T03: Detect duplicates while loading | Linear search | `loadProducts`, `hasInventoryEntry` | Keeps  only the first line when product id or store id, product id pair appears twice |
| T08: Find other stores | Linear search | `availableElsewhere(inventory, store, productId)` | Find other store that have the product  for an out of stock product,  `printOtherStores()` prints the stores |
| T12: Best substitutes by store | Linear search | `hasStore(stores, id)` | Builds a list of stores for BEST SUBSTITUTE BY STORE |