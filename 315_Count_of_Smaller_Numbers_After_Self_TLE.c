#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}

typedef struct _MY_TREE  MY_TREE;

struct _MY_TREE {
  int        Val;
  int        LessCount;
  MY_TREE    *Left;
  MY_TREE    *Right;
};


MY_TREE *Insert (MY_TREE *Node, int Num, int *Count) {


  if (Node == NULL) {
     Node = malloc (sizeof (MY_TREE));
     Node->Val = Num;
     Node->LessCount = 0;
     Node->Left = NULL;
     Node->Right = NULL;
     return Node;
  }
  if (Num <= Node->Val) {
    Node->LessCount++;
    Node->Left = Insert (Node->Left, Num, Count);
  } else {
    *Count = *Count + Node->LessCount + 1;
    Node->Right = Insert (Node->Right, Num, Count);
  }

  return Node;
}

//
// You are given an integer array nums and you have to return a new counts array. The counts
// array has the property where counts[i] is the number of smaller elements to the
// right of nums[i].
//
// Input: nums = [5,2,6,1]
// Output: [2,1,1,0]
// Explanation:
// To the right of 5 there are 2 smaller elements (2 and 1).
// To the right of 2 there is only 1 smaller element (1).
// To the right of 6 there is 1 smaller element (1).
// To the right of 1 there is 0 smaller element.
//
// Input: nums = [-1]
// Output: [0]
//
// Input: nums = [-1,-1]
// Output: [0,0]
//
int* countSmaller(int* nums, int numsSize, int* returnSize){
  int      *Result;
  int      Index;
  int      Count;
  MY_TREE  *MyTree;

  //
  // TLE !!!! Using Binary search tree. What should I Improve?
  //
  *returnSize = numsSize;
  Result = (int *)malloc (numsSize * sizeof (int));
  MyTree   = NULL;
  for (Index = numsSize - 1; Index >= 0; Index--) {
    Count = 0;
    MyTree = Insert (MyTree, nums[Index], &Count);
    Result[Index] = Count;
  }

  return Result;
}


void
main (
  void
  )
{
  int Num1[4] = {5, 2, 6, 1};
  int Num2[1] = {-1};
  int Num3[2] = {-1 , -1};
  int ReturnSize;
  int *ReturnBuffer;

  ReturnBuffer = countSmaller (Num1, 4, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
  ReturnBuffer = countSmaller (Num2, 1, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
  ReturnBuffer = countSmaller (Num3, 2, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
}




