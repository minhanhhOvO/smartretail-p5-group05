# T03 - loadInventory (path, inventory)
Input: `path` (`string`), `inventory` (reference to `vector<StockItem>`).  
Output: `true` if the file opens, `false` otherwise; `inventory` holds the valid lines.
# T03 - splitInventoryLine(line, fields)
Input: `line` (`string`), `fields` (reference to `vector<string>`).  
Output: none; `fields` holds the comma-separated values.
# T03 - checkInventoryLine(fields, inventory, item, reason)
Input: `fields` (`vector<string>`), `inventory` (`vector<StockItem>`), `item` (reference to `StockItem`), `reason` (reference to `string`).  
Output: `true` if the line is valid and `item` is filled; `false` with `reason` set otherwise.
# T03 - parseQuantity(text, value)
Input: `text` (`string`), `value` (reference to `int`).  
Output: `true` and `value` set if `text` is 1-9 digits; `false` otherwise.
# T03 - hasInventoryEntry(inventory, store, productId)
Input: `inventory` (`vector<StockItem>`), `store` (`string`), `productId` (`string`).  
Output: `true` if the (`store`, `productId`) pair already exists; `false` otherwise.

![Flowchart T03 loadInventory](T03-loadInventory.drawio.png)
![Flowchart T03 splitInventoryLine](T03-splitInventoryLine.drawio.png)
![Flowchart T03 checkInventoryLine](T03-checkInventoryLine.drawio.png)
![Flowchart T03 hasInventoryEntry](T03-parseQuantity.drawio.png)
![Flowchart T03 parseQuantity](T03-hasInventoryEntry.drawio.png)

### Pseudocode: loadInventory, splitInventoryLine, checkInventoryLine, parseQuantity, hasInventoryEntry

```
FUNCTION loadInventory(path, inventory)
    CLEAR inventory
    OPEN file at path
    IF file is not opened THEN
        PRINT error to cerr
        RETURN false
    READ header line
    lineNumber = 1
    WHILE next line can be read
        lineNumber = lineNumber + 1
        IF line is not empty AND last character is '\r' THEN
            REMOVE last character
        IF line is empty THEN
            CONTINUE
        CALL splitInventoryLine(line, fields)
        CALL checkInventoryLine(fields, inventory, item, reason)
        IF checkInventoryLine returned false THEN
            PRINT "inventory.csv: Line <lineNumber>: <reason> -> skipped" to cerr
        ELSE
            ADD item to inventory
    CLOSE file
    RETURN true

FUNCTION splitInventoryLine(line, fields)
    CLEAR fields
    current = ""
    i = 0
    WHILE i < line.size()
        IF line[i] == ',' THEN
            ADD current to fields
            current = ""
        ELSE
            APPEND line[i] to current
        i = i + 1
    ADD current to fields

FUNCTION checkInventoryLine(fields, inventory, item, reason)
    IF fields.size() != 3 THEN
        reason = "expected 3 columns"
        RETURN false
    item.store = fields[0]
    item.productId = fields[1]
    IF item.store is empty OR item.productId is empty THEN
        reason = "empty store_id or product_id"
        RETURN false
    CALL parseQuantity(fields[2], item.quantity)
    IF parseQuantity returned false THEN
        reason = "stock must be a non-negative integer"
        RETURN false
    CALL hasInventoryEntry(inventory, item.store, item.productId)
    IF hasInventoryEntry returned true THEN
        reason = "duplicate (store_id, product_id)"
        RETURN false
    RETURN true

FUNCTION parseQuantity(text, value)
    IF text is empty OR text.size() > 9 THEN
        RETURN false
    value = 0
    i = 0
    WHILE i < text.size()
        IF text[i] is not a digit '0'-'9' THEN
            RETURN false
        value = value * 10 + digit value of text[i]
        i = i + 1
    RETURN true

FUNCTION hasInventoryEntry(inventory, store, productId)
    i = 0
    WHILE i < inventory.size()
        IF inventory[i].store == store AND inventory[i].productId == productId THEN
            RETURN true
        i = i + 1
    RETURN false 
```
