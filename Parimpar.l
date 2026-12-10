[A]       IF X1 != 0 GOTO B
            Z1 <- Z1 + 1
            IF Z1 != 0 GOTO E
[B] X1 <- X1 - 1
            Y <- Y + 1
            IF X1 != 0 GOTO C
            Z1 <- Z1 + 1
            IF Z1 != 0 GOTO E
[C]   X1 <- X1 - 1
            Y <- Y - 1
            IF X1 != 0 GOTO B