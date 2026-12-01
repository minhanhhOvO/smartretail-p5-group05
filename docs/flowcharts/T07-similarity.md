# T07 – similarity(q, c, reasons)

Input: `q` (queried `Product`), `c` (candidate `Product`), `reasons` (reference to `string`).  
Output: `sim` (integer, 0–10); `reasons` updated with comma-separated scoring reasons.

![Flowchart T07](T07-similarity.drawio.png)

Pseudocode:
```text
sim = 0
reasons = ""

IF c.category == q.category THEN
    sim = sim + 4
    IF reasons != "" THEN reasons = reasons + ", "
    reasons = reasons + "category +4"
END IF

IF c.brand == q.brand THEN
    sim = sim + 3
    IF reasons != "" THEN reasons = reasons + ", "
    reasons = reasons + "brand +3"
END IF

IF llabs(c.price - q.price) * 100 < 20 * q.price THEN
    sim = sim + 2
    IF reasons != "" THEN reasons = reasons + ", "
    reasons = reasons + "close price +2"
END IF

IF abs(c.ratingTenths - q.ratingTenths) < 3 THEN
    sim = sim + 1
    IF reasons != "" THEN reasons = reasons + ", "
    reasons = reasons + "close rating +1"
END IF

RETURN sim
```
