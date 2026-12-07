# T14: exportTopK(path, store, match, k)
![Flowchart T14](T14-exportTopK.drawio.png)
Pseudocode:
```
START: exportTopK(path, store, match, k)
    OPEN ofstream output(path)
    IF file is not opened
        PRINT cerr: Can't write export file
        END: return false
    END IF
    WRITE header line
    IF matches.size < k
        SET shown = matches.size
    ELSE 
        SET shown = k
    END IF
    SET i = 0
    FOR i < shown, ++i
        WRITE i+1, store, product.id, sim, stock, finalScore
    END FOR
    CLOSE file
    END: return true
    ```