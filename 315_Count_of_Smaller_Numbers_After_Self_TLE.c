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

#if 0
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
//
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

#endif

//
// Runtime: 595 ms
// Memory Usage: 58.8 MB
//
// Copy from LeetCode, need study it.
//
#define LSB(x)  ((x) & -(x))    // zeroes all the bits except the least significant one

int MAX(int x, int y) { return x > y ? x : y; }
int MIN(int x, int y) { return x < y ? x : y; }


//#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))
//#define MIN(X, Y) (((X) > (Y)) ? (X) : (Y))

int get_sum(int *tree, int size, int i)
{
    int sum = 0;

    while (i > 0) {
        sum += tree[i];
        i -= LSB(i);
    }

    return sum;
}

void update(int *tree, int size, int i)
{
    while (i < size) {
        tree[i]++;
        i += LSB(i);
    }
}

int *countSmaller(int *nums, int size, int *returnSize)
{
    int *res = NULL;
    int min_elem = INT_MAX;
    int max_elem = INT_MIN;

    *returnSize = size;
    if (!size)
        return NULL;

    res = malloc(size * sizeof(int));

    for (int i = 0; i < size; ++i)
        min_elem = MIN(min_elem, nums[i]);

    for (int i = 0; i < size; ++i) {
        nums[i] = nums[i] - min_elem + 1;
        max_elem = MAX(max_elem, nums[i]);
    }

//    int tree[max_elem + 1];
    int *tree;
    tree = malloc ((max_elem + 1) * sizeof (int));
    memset(tree, 0x0, (max_elem + 1) * sizeof (int));

    for (int i = size - 1; i >= 0; --i) {
        res[i] = get_sum(tree, max_elem + 1, nums[i] - 1);
        update(tree, max_elem + 1, nums[i]);
    }

    return res;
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




