![Flowcharts T10 printReport](T10-printReport.drawio.png)
![Flowcharts T10 formatPrice](T10-formatPrice.drawio.png)

```text
FUNCTION printReport(query, matches, store, hasMaxPrice, excluded)

    PRINT "QUERY"
    PRINT query information
    PRINT selected store
    PRINT table headers:
        Product
        Price
        Similarity
        Stock
        Adjustment
        Final Score

    FOR each Match m in matches
        FORMAT m.product.price with thousands separators
        PRINT m.name
        PRINT formatted price
        PRINT m.sim
        PRINT m.stock
        PRINT m.adj
        PRINT m.finalScore
        IF m.stock <= 0
            PRINT "<< OUT OF STOCK"
        END IF
    END FOR

    IF hasMaxPrice is TRUE
        PRINT "Excluded: ", excluded
    END IF
FUNCTION formatPrice(price)
    CONVERT price to string with thousands separators (e.g., "," or ".")
    RETURN formatted string
END FUNCTION

FUNCTION printReport(query, matches, store, hasMaxPrice, excluded)
    PRINT "QUERY"
    PRINT query information
    PRINT selected store

    IF matches.empty() is TRUE
        PRINT "No matches found.\n"
        PRINT "=========\n"
        RETURN
    END IF

    PRINT table headers (5 columns):
        Product
        Similarity
        Stock
        Adjustment
        Final Score

    FOR each Match m in matches
        SET formattedPrice = formatPrice(m.product.price) // Gọi hàm định dạng nếu cần dùng
        SET productInfo = m.productId + " " + m.name

        PRINT productInfo
        PRINT m.sim
        PRINT m.stock
        PRINT m.adj
        PRINT m.finalScore

        IF m.stock <= 0
            PRINT "<< OUT OF STOCK"
        END IF
    END FOR

    IF hasMaxPrice is TRUE
        PRINT "Excluded: ", excluded
    END IF

    PRINT "=========\n"
END FUNCTION
```
