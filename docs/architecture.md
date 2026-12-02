# Architecture

## 1. Overall program flow

## 2. Flowchart and pseudocode for core function
[T07: Similarity flowchart and pseudocode](flowcharts/T07-similarity.md)
## 3.Function diagram and data
```
main
├──
├──loadProducts  
|  └──toTenths
├──loadInventory
|  └──splitInventoryLine
|  └──checkInventoryLine
|     └──parseQuantity
|     └──hasInventoryEntry
├──sortProductsById
├──findProducts
├──rankMatches
|  └──similarity
|  └──stockOf
|  └──availabilityAdjustment
|  └──sortMatches
|     └──comesBefore
├──printReport
├──printTopK
├──printBestSubstitutes
```
| struct | Fields | Used at |
| - | - | - |
| `Product` | `id, name, category, brand, price, ratingTenths` | `loadProducts`, `sortProductsById`|
| `StockItem ` | `storeId, productId, stock` | `loadInventory` |
| `Match` | `product, sim, stock, adj, finalScore, reasons` | `sortMatches`|
| `Options` | `dataFolder, productId, storeId, k, hasMaxPrice, maxPrice, brand, exportPath` ||
## 4. Input/Output data
**Input data: ** `products.csv`, `inventory.csv`, Command line `p5 <data_folder> <product_id> [store_id] [K] [max_price] [--brand <brand>]
[--export <file.csv>]`
**Output data:** `QUERY` line, full table, Top-K with reasons and stock labels (other stores with stock for out-of-stock items), rank-drop note, `BEST SUBSTITUTE BY STORE`, and the number of products excluded by max price. Optional `--export` writes the Top-K to CSV.
**What this project does NOT do:** P5 only reads stock for ranking. The program does not classify stock alerts and does not compute orders.
## 5. Algorithm
Sorting, searching
| Task | Algorithm | Function | Why |
| - | - | - | - |
| Sort products by id | Bubble sort | sortProductsById(products) | findProduct use binary search which needs a sorted vector |
