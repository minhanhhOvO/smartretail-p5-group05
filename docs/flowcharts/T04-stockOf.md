# T04 – stockOf(inventory, store, productId)

Input: inventory, store, productId.

Output: record index or -1.

![Flowchart stockOf](T04-stockOf.drawio.png)

Pseudocode:

```text
START stockOf(inventory, store, productId)
    i = 0
    WHILE i < inventory.size()
        IF storeId == store && productId == productId THEN
            RETURN i
        END IF
        ++i
    END WHILE
    RETURN -1
END
