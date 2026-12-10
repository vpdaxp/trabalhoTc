[A] IF X1 != 0 GOTO B
    Z1 <- Z1 + 1
    IF Z1 != 0 GOTO C
[B] X1 <- X1 - 1
    Y <- Y + 1
    IF X1 != 0 GOTO B
[C] IF X2 != 0 GOTO D
    Z1 <- Z1 + 1
    IF Z1 != 0 GOTO E
[D] X2 <- X2 - 1
    Y <- Y + 1
    IF X2 != 0 GOTO D