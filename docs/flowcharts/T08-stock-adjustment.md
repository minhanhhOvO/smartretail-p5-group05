# T08 – availabilityAdjustment(stock)

Input: `stock` (integer, stock of the product in the current store; 0 if there is no stock line).
Output: adjustment (integer): `-5` if `stock <= 0`, `0` if `stock` is 1–2, `+1` if `stock >= 3`.

![Flowchart T08 availabilityAdjustment](T08-availabilityAdjustment.drawio.png)

Pseudocode:
```text
FUNCTION availabilityAdjustment(stock)
    IF stock <= 0 THEN RETURN -5
    IF stock <= 2 THEN RETURN 0
    RETURN 1
```

# T08 – availableElsewhere(inventory, store, productId)

Input: `inventory` (`vector<StockItem>`), `store` (current store id), `productId` (product id).
Output: `stores` (`vector<string>`): ids of the other stores that have `productId` with `quantity >= 1`, in the order they appear in `inventory`; empty if there is none.

![Flowchart T08 availableElsewhere](T08-availableElsewhere.drawio.png)

Pseudocode:
```text
FUNCTION availableElsewhere(inventory, store, productId)
    stores = empty list
    i = 0
    WHILE i < inventory.size()
        IF inventory[i].productId == productId
           AND inventory[i].store != store
           AND inventory[i].quantity >= 1 THEN
            ADD inventory[i].store to stores
        i = i + 1
    RETURN stores
```