# T06: comesBefore(a. b)
Input: `a, b` (`finalScore, sim, product. ratingTenths, product.id` of both matches)
Output: true if a must be listed before b, otherwise false
![Flowchart T06 comesBefore](T06-comesBefore.drawio.png)
Pseudocode:
```
START comesBefore(a, b)
  IF a.finalScore != b.finalScore
    RETURN a.finalScore > b.finalScore
  END IF
  IF a.sim != b.sim
    RETURN a.sim > b.sim
  END IF
  IF a.product.ratingTenths != b.product.ratingTenths
    RETURN product.ratingTenths > b.product.ratingTenths
  END IF
  RETURN a.product.id < b.product.id
END
```
# T06: sortMatches(match)
Input: Unsorted `matches`
Output: Sorted `matches` (following this order: descending final score, descending sim, descending rating, ascending id)
![Flowchart T06 sortMatches](T06-sortMatches.drawio.png)
Pseudocode:
```
START sortMatches(matches)
    n = (int) number of matches
    pass = 0

    WHILE pass < n - 1 DO
        i = 0
        WHILE i < n - 1 - pass DO
            IF comesBefore(matches[i + 1], matches[i]) returns is true THEN 
                temp = products[i]
                products[i] = products[i + 1]
                products[i + 1] = temp
            END IF
            i = i + 1
        END WHILE
        pass = pass + 1
    END WHILE
END
```