#T05 sortProductsById(products)
![Flowchart T05](T05-sortProductsById.drawio.png)
Pseudocode:
```
START sortProductsById(products)
    n <- (int) number of products
    pass <- 0

    WHILE pass < n - 1 DO
        i <- 0
        WHILE i < n - 1 - pass DO
            IF products[i].id > products[i + 1].id THEN 
                temp <- products[i]
                products[i] <- products[i + 1]
                products[i + 1] <- temp
            END IF
            i <- i + 1
        END WHILE
        pass <- pass + 1
    END WHILE
END
```