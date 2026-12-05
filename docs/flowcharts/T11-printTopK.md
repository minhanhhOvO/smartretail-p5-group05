# T11 - printTopK(ranked, k, store, inventory)

Input: `ranked` (reference to vector of `Match`), `k` (maximum number of products to display), `store` (current store ID), `inventory` (reference to vector of `StockItem`).  
Output: Displays Top K products with product IDs, names, final scores, stock status, and recommendation reasons.

![Flowchart T11 printTopK](T11-printTopK.drawio.png)

Pseudocode:
```text
FUNCTION printTopK(ranked, k, store, inventory)
    SET shown = MIN(ranked.size(), k)

    IF shown <= 0 THEN
        DISPLAY "No similar products found."
        RETURN
    END IF

    DISPLAY "TOP ", shown, " SIMILAR PRODUCTS"

    FOR i = 0 TO shown - 1
        SET m = ranked[i]

        DISPLAY i + 1, ". ", m.product.id, " ",
                m.product.name, " ", m.finalScore, " pts "

        IF m.stock <= 0 THEN
            DISPLAY "OUT OF STOCK - pre-order"
        ELSE IF m.stock <= 2 THEN
            DISPLAY "only ", m.stock, " left"
        ELSE
            DISPLAY m.stock, " in stock"
        END IF

        DISPLAY "   reasons: ", m.reasons

        IF m.stock <= 0 THEN
            CALL printOtherStores(inventory, store, m.product.id)
        END IF
    END FOR

    CALL printDropNote(ranked)
END FUNCTION
```
# T11 - printDropNote(ranked)

Input: `ranked` (reference to vector of `Match`).  
Output: Displays a note if the most similar product is out of stock and ranked below first place.

![Flowchart T11 printDropNote](T11-printDropNote.drawio.png)

Pseudocode:
```text
FUNCTION printDropNote(ranked)
    IF ranked is empty THEN
        RETURN
    END IF

    SET best = 0

    FOR i = 1 TO ranked.size() - 1
        IF ranked[i].sim > ranked[best].sim THEN
            SET best = i
        END IF
    END FOR

    IF ranked[best].stock <= 0 AND best > 0 THEN
        DISPLAY "Note: ", ranked[best].product.id,
                " is the most similar (", ranked[best].sim,
                "/10) but drops to rank ", best + 1,
                " because it is out of stock."
    END IF
END FUNCTION
```
# T11 - printOtherStores(inventory, store, productId)

Input: `inventory` (reference to vector of `StockItem`), `store` (current store ID), `productId` (product ID).  
Output: Displays other stores where the product is available, or "no other store".

![Flowchart T11 printOtherStores](T11-printOtherStores.drawio.png)

Pseudocode:
```text
FUNCTION printOtherStores(inventory, store, productId)
    SET others = availableElsewhere(inventory, store, productId)

    DISPLAY "   in stock at: "

    IF others is empty THEN
        DISPLAY "no other store"
    ELSE
        FOR j = 0 TO others.size() - 1
            IF j > 0 THEN
                DISPLAY ", "
            END IF
            DISPLAY others[j]
        END FOR
    END IF

    DISPLAY new line
END FUNCTION
```