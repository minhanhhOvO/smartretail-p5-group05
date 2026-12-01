# T02 - loadProducts(path, products)
![Flowchart T02](T02-loadProducts.drawio.png)
Pseudocode:
```
FUNCTION loadProducts(path, products) RETURNS boolean
    OPEN file at path
    IF file did not open
        PRINT to cerr: "Can't open file"
        RETURN false
    END IF

    READ header line
    lineNumber = 1

    WHILE next line read
        lineNumber = lineNumber + 1
        SPLIT line into columns

        IF number of columns is not 6 THEN
            PRINT to cerr: "Line " + lineNumber + ": Missing columns"
            CONTINUE with the next line
        END IF

        IF column is empty THEN
            PRINT to cerr: "Line" + lineNumber + ": Empty columns"
            CONTINUE with the next line
        END IF

        IF NOT (price is an integer AND price >= 0) THEN
            PRINT to cerr: "Line " + lineNumber + ": Invalid price"
            CONTINUE with the next line
        END IF

        IF NOT (rating is a valid number AND rating >= 0 AND rating <= 5) THEN
            PRINT to cerr: "Line " + lineNumber + ": Invalid rating"
            CONTINUE with the next line
        END IF

        IF a product with the same product_id is already in products THEN
            PRINT to cerr: "Line " + lineNumber + ": Product already existed"
            CONTINUE with the next line            // the first line is kept
        END IF

        CREATE a Product from the columns
        ADD the Product to products
    END WHILE

    CLOSE file
    RETURN true
END FUNCTION
```