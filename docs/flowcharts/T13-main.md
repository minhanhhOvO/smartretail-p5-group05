# T13 – `main(argc, argv)`

Input: command-line arguments specifying the data folder, query product, store, K, optional price cap, brand filter, and export path.

Output: console report and optional CSV; returns `0` on success or `1` on error.

![Flowchart of main](T13-main.drawio.png)

## Pseudocode

```text
START main(argc, argv)
    SET options = default Options

    IF NOT parseArguments(argc, argv, options) THEN
        RETURN 1
    END IF

    SET products = empty vector
    SET inventory = empty vector

    IF NOT loadProducts(options.folder + "/products.csv", products) THEN
        RETURN 1
    END IF

    CALL sortProductsById(products)

    IF NOT loadInventory(options.folder + "/inventory.csv", inventory) THEN
        RETURN 1
    END IF

    SET position = findProduct(products, options.productId, 0, size(products) - 1)
    IF position < 0 THEN
        PRINT error "query product not found" TO stderr
        RETURN 1
    END IF

    SET excluded = 0
    SET matches = rankMatches(products[position], products, inventory,
                              options.storeId, options.hasMaxPrice,
                              options.maxPrice, options.brand, excluded)

    CALL printReport(products[position], products, inventory,
                     matches, options, excluded)

    IF options.exportRequested AND
       NOT exportTopK(matches, options) THEN
        RETURN 1
    END IF

    RETURN 0
END
```

`printReport()` calls `printTopK()` (T11) and `printBestSubstitutes()` (T12). They are therefore included in the report step rather than called a second time from `main()`.
