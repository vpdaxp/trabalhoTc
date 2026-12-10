Y <- Y + 1
[EXP]      IF X2 != 0 GOTO PASSO
           Z3 <- Z3 + 1
           IF Z3 != 0 GOTO FIM
[PASSO]    X2 <- X2 - 1
[MOVE_Y]   IF Y != 0 GOTO TRANSF
           Z3 <- Z3 + 1
           IF Z3 != 0 GOTO MULT
[TRANSF]   Y <- Y - 1
           Z1 <- Z1 + 1
           IF Y != 0 GOTO TRANSF
[MULT]     IF Z1 != 0 GOTO LOOP_Z1
           Z3 <- Z3 + 1
           IF Z3 != 0 GOTO EXP
[LOOP_Z1]  Z1 <- Z1 - 1
[SOMA_X1]  IF X1 != 0 GOTO ADD
           Z3 <- Z3 + 1
           IF Z3 != 0 GOTO REST_X1
[ADD]      X1 <- X1 - 1
           Y <- Y + 1
           Z2 <- Z2 + 1
           IF X1 != 0 GOTO ADD
[REST_X1]  IF Z2 != 0 GOTO VOLTA_X1
           Z3 <- Z3 + 1
           IF Z3 != 0 GOTO MULT
[VOLTA_X1] Z2 <- Z2 - 1
           X1 <- X1 + 1
           IF Z2 != 0 GOTO VOLTA_X1
           Z3 <- Z3 + 1
           IF Z3 != 0 GOTO MULT