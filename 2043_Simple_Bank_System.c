#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

PrintTwoDimensionalArray (int ** matrix, int matrixSize, int matrixColSize) {

  int Row;
  int Col;

  printf ("\n");
  for (Row = 0; Row < matrixSize; Row++) {
    for (Col = 0; Col < matrixColSize; Col++) {
       printf ("  %3d", matrix [Row][Col]);
    }
    printf ("\n");
  }
  printf ("\n");

}

PrintTwoDimensionalBool (bool ** matrix, int matrixSize, int matrixColSize) {

  int Row;
  int Col;

  printf ("\n");
  for (Row = 0; Row < matrixSize; Row++) {
    for (Col = 0; Col < matrixColSize; Col++) {
       printf ("  %3d", matrix [Row][Col] ? 1 : 0);
    }
    printf ("\n");
  }
  printf ("\n");

}

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}

void
PrintStrings (char **matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %s", matrix[Row]);
  }
  printf ("\n");
}

void
PrintlldArray (long long *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3lld", matrix[Row]);
  }
  printf ("\n");
}

//
// You have been tasked with writing a program for a popular bank that will automate all its incoming transactions (transfer, deposit, and withdraw). The bank has n accounts numbered from 1 to n. The initial balance of each account is stored in a 0-indexed integer array balance, with the (i + 1)th account having an initial balance of balance[i].
//
// Execute all the valid transactions. A transaction is valid if:
//
// The given account number(s) are between 1 and n, and
// The amount of money withdrawn or transferred from is less than or equal to the balance of the account.
// Implement the Bank class:
//
// Bank(long[] balance) Initializes the object with the 0-indexed integer array balance.
// boolean transfer(int account1, int account2, long money) Transfers money dollars from the account numbered account1 to the account numbered account2. Return true if the transaction was successful, false otherwise.
// boolean deposit(int account, long money) Deposit money dollars into the account numbered account. Return true if the transaction was successful, false otherwise.
// boolean withdraw(int account, long money) Withdraw money dollars from the account numbered account. Return true if the transaction was successful, false otherwise.
//
//
// Example 1:
//
// Input
// ["Bank", "withdraw", "transfer", "deposit", "transfer", "withdraw"]
// [[[10, 100, 20, 50, 30]], [3, 10], [5, 1, 20], [5, 20], [3, 4, 15], [10, 50]]
// Output
// [null, true, true, true, false, false]
//
// Explanation
// Bank bank = new Bank([10, 100, 20, 50, 30]);
// bank.withdraw(3, 10);    // return true, account 3 has a balance of $20, so it is valid to withdraw $10.
//                          // Account 3 has $20 - $10 = $10.
// bank.transfer(5, 1, 20); // return true, account 5 has a balance of $30, so it is valid to transfer $20.
//                          // Account 5 has $30 - $20 = $10, and account 1 has $10 + $20 = $30.
// bank.deposit(5, 20);     // return true, it is valid to deposit $20 to account 5.
//                          // Account 5 has $10 + $20 = $30.
// bank.transfer(3, 4, 15); // return false, the current balance of account 3 is $10,
//                          // so it is invalid to transfer $15 from it.
// bank.withdraw(10, 50);   // return false, it is invalid because account 10 does not exist.
//
//
// Runtime  10     ms  Beats  77.78%
// Memory   58.32  MB  Beats  70.37%
//

typedef struct {
  int        Size;
  long long  *Balance;
} Bank;


Bank* bankCreate(long long* balance, int balanceSize) {
  Bank  *bank;

  bank = malloc (sizeof (Bank));
  bank->Balance = malloc ((balanceSize + 1) * sizeof (long long));
  bank->Size    = balanceSize;
  for (int i = 0; i < balanceSize; i++) {
    bank->Balance[i + 1] = balance[i];
  }
  return bank;
}

bool bankTransfer(Bank* obj, int account1, int account2, long long money) {

  if (account1 > obj->Size || account2 > obj->Size) {
    return false;
  }
  if (obj->Balance[account1] - money < 0) {
    return false;
  }
  obj->Balance[account1] -= money;
  obj->Balance[account2] += money;
  return true;

}

bool bankDeposit(Bank* obj, int account, long long money) {
  if (account > obj->Size ) {
    return false;
  }
  obj->Balance[account] += money;
  return true;
}

bool bankWithdraw(Bank* obj, int account, long long money) {

  if (account > obj->Size ) {
    return false;
  }
  if (obj->Balance[account] - money < 0) {
    return false;
  }
  obj->Balance[account] -= money;
  return true;
}

void bankFree(Bank* obj) {
  free (obj->Balance);
  free (obj);
}


int
main (
  void
  )
{
//  int  Res;
//  //
//  //Example 1:
//  //
//  //Input: n = 4
//  //Output: 10
//  //Explanation: After the 4th day, the total is 1 + 2 + 3 + 4 = 10.
//  //Example 2:
//  //
//  //Input: n = 10
//  //Output: 37
//  //Explanation: After the 10th day, the total is (1 + 2 + 3 + 4 + 5 + 6 + 7) + (2 + 3 + 4) = 37. Notice that on the 2nd Monday, Hercy only puts in $2.
//  //Example 3:
//  //
//  //Input: n = 20
//  //Output: 96
//  //Explanation: After the 20th day, the total is (1 + 2 + 3 + 4 + 5 + 6 + 7) + (2 + 3 + 4 + 5 + 6 + 7 + 8) + (3 + 4 + 5 + 6 + 7 + 8) = 96.
//  //
//  printf ("\n\n");
//  Res = totalMoney (4);
//  if (Res == 10) {
//    printf ("The test reuslt is passed and the result is %d\n", Res);
//  } else {
//    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 10, Res);
//  }
//  Res = totalMoney (10);
//  if (Res == 37) {
//    printf ("The test reuslt is passed and the result is %d\n", Res);
//  } else {
//    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 37, Res);
//  }
//
//  Res = totalMoney (20);
//  if (Res == 96) {
//    printf ("The test reuslt is passed and the result is %d\n", Res);
//  } else {
//    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 96, Res);
//  }

  return 0;
}