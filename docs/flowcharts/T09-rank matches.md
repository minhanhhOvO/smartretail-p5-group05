![Flowchart T09 rankMatches](T09-rank-matches.drawio.png)
```text
FUNCTION rankMatches(query, products, inventory, store,
                     hasMaxPrice, maxPrice, brand, excluded)

    CREATE empty list matches
    SET excluded = 0

    FOR each product p in products

        // Exclude the query product itself
        IF p.id equals query.id
            CONTINUE
        END IF

        // Apply maximum price filter
        IF hasMaxPrice AND p.price > maxPrice
            INCREASE excluded by 1
            CONTINUE
        END IF

        // Apply brand filter
        IF brand is not empty AND p.brand does not equal brand
            CONTINUE
        END IF

        // Calculate similarity score
        CREATE new Match m
        SET m.product = p
        SET m.productId = p.id
        SET m.name = p.name
        SET m.sim = similarity(query, p, m.reasons)

        // Find stock quantity at the selected store
        SET stockIndex = stockOf(inventory, store, p.id)

        IF stockIndex equals -1
            SET m.stock = 0
        ELSE
            SET m.stock = inventory[stockIndex].quantity
        END IF

        // Calculate availability adjustment
        SET m.adj = availabilityAdjustment(m.stock)

        // Calculate final score
        SET m.finalScore = m.sim + m.adj

        ADD m to matches

    END FOR

    CALL sortMatches(matches)
    RETURN matches
END FUNCTION
```
