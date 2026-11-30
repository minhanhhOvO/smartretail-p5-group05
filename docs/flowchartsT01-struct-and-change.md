BEGIN 

    DEFINE STRUCTURE Product
        id              : INTEGER
        name            : STRING
        category        : STRING
        brand           : STRING
        price           : DOUBLE
        ratingTenths    : INTEGER
    END STRUCTURE

    DEFINE STRUCTURE StockItem
        productId       : INTEGER
        quantity        : INTEGER
        store           : STRING
    END STRUCTURE

    DEFINE STRUCTURE Match
        productId       : INTEGER
        sim             : DOUBLE
        stock           : DOUBLE
        adj             : DOUBLE
        finalScore      : DOUBLE
        reasons         : LIST OF STRING
    END STRUCTURE


    FUNCTION toTenths(text, value)

        INPUT: rating text
        OUTPUT: converted integer value

        CONVERT text INTO rating

        IF conversion fails THEN
            RETURN FALSE
        END IF

        IF rating is not a finite number THEN
            RETURN FALSE
        END IF

        IF rating < 0 OR rating > 5 THEN
            RETURN FALSE
        END IF

        converted = ROUND(rating * 10)

        IF ABS(rating * 10 - converted) > 0.000000001 THEN
            RETURN FALSE
        END IF

        value = converted

        RETURN TRUE

    END 
