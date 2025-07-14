#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("Row=%d  %d\n", Row, matrix[Row]);
  }
  printf ("\n");
}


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

struct ListNode {
    int    val;
    struct ListNode *next;
};

void InsertNode (struct ListNode* Head, struct ListNode* Node) {
   if (Head == NULL) {
     return;
   }
   while (Head->next != NULL) {
     Head = Head->next;
   }
   Head->next = Node;
}

//
// Given head which is a reference node to a singly-linked list. The value of each node in the linked
// list is either 0 or 1. The linked list holds the binary representation of a number.
//
// Return the decimal value of the number in the linked list.
//
// The most significant bit is at the head of the linked list.
//
// Constraints:
//
// The Linked List is not empty.
// Number of nodes will not exceed 30.
// Each node's value is either 0 or 1.
//
// /**
//  * Definition for singly-linked list.
//  * struct ListNode {
//  *     int val;
//  *     struct ListNode *next;
//  * };
//  */
//
// Runtime  0    ms  Beats  100.00%
// Memory   8.33 MB  Beats  27.92%
//
int getDecimalValue(struct ListNode* head) {
  int  Val;

  Val = 0;
  while (head != NULL) {
    Val = Val * 2 + head->val;
    head = head->next;
  }

  return Val;

}


int
main (
  void
  )
{
  struct ListNode Head1 = {1};
  struct ListNode Node11 = {0};
  struct ListNode Node12 = {1};
  struct ListNode Head2 = {0};
  int             Result;
  //
  //Example 1:
  //
  //
  //Input: head = [1,0,1]
  //Output: 5
  //Explanation: (101) in base 2 = (5) in base 10
  //Example 2:
  //
  //Input: head = [0]
  //Output: 0
  //
  printf ("\n\n");

  InsertNode (&Head1, &Node11);
  InsertNode (&Head1, &Node12);


  Result = getDecimalValue (&Head1);
  if (Result == 5) {
    printf ("The test reuslt is passed and the value is %d.\n", Result);
  } else {
    printf ("The test result is failed. The expected value is %d but the value is %d\n", 5, Result);
  }

  Result = getDecimalValue (&Head2);
  if (Result == 0) {
    printf ("The test reuslt is passed and the value is %d.\n", Result);
  } else {
    printf ("The test result is failed. The expected value is %d but the value is %d\n", 0, Result);
  }

  return 0;
}