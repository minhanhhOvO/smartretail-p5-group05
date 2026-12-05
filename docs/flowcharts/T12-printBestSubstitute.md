# T12 – printBestSubstitutes(query, products, inventory, currentStore, hasMaxPrice, maxPrice, brand)

Input: `query` (queried `Product`), `products`, `inventory`, `currentStore` (store id), `hasMaxPrice`, `maxPrice`, `brand` (filters).  
Output: prints one line per store with its top product, final score and stock; marks `<- current store`.

![Flowchart T12 printBestSubstitute](T12-printBestSubstitute.drawio.png)
Pseudocode:
```text
FUNCTION printBestSubstitutes(query, products, inventory, currentStore, hasMaxPrice, maxPrice, brand)
    stores = empty list
    i = 0
    WHILE i < inventory.size()
        CALL hasStore(stores, inventory[i].store)
        IF hasStore returned false THEN
            ADD inventory[i].store to stores
        i = i + 1
    PRINT "BEST SUBSTITUTE BY STORE"
    s = 0
    WHILE s < stores.size()
        excluded = 0
        ranked = rankMatches(query, products, inventory, stores[s], hasMaxPrice, maxPrice, brand, excluded)
        PRINT stores[s]
        IF ranked is empty THEN
            PRINT " no similar product"
        ELSE
            top = ranked[0]
            PRINT " ", top.productId, top.product.name, top.finalScore, "pts stock", top.stock
        IF stores[s] == currentStore THEN
            PRINT " <- current store"
        PRINT newline
        s = s + 1
```
# T12 – hasStore(stores, id)

Input: `stores` (`vector<string>`), `id` (store id).  
Output: `true` if `id` is already in `stores`, otherwise `false`.

![Flowchart T12 hasStore](T12-hasStore.drawio.png)
Pseudocode:
```text
FUNCTION hasStore(stores, id)
    i = 0
    WHILE i < stores.size()
        IF stores[i] == id THEN
            RETURN true
        i = i + 1
    RETURN false
```