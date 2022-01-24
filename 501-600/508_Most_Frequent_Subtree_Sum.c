#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"


void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

struct TreeNode* newNode(int val)
{
    struct TreeNode* node = (struct TreeNode*)
                        malloc(sizeof(struct TreeNode));
    node->val   = val;
    node->left   = NULL;
    node->right  = NULL;
    return(node);
}


struct TreeNode* insert(struct TreeNode* node, int val)
{

    /* 1.  Perform the normal BST insertion */
    if (node == NULL)
        return(newNode(val));

    if (val < node->val)
        node->left  = insert(node->left, val);
    else if (val > node->val)
        node->right = insert(node->right, val);
    else // Equal keys are not allowed in BST
        return node;

    return node;
}



#if 0
typedef struct {
  int            Id;
  int            Count;
  UT_hash_handle hh;
} HASH_DATA;

HASH_DATA    *t;
int          mMaxFreq;

HASH_DATA *FindValue (int Value) {
    HASH_DATA     *Data;
    HASH_FIND_INT(t, &Value, Data);
    return Data;
}

int AddValue (int Value) {
  HASH_DATA     *Data;

  Data = FindValue(Value);
  if(Data == NULL){
    Data = (HASH_DATA *)malloc (sizeof(HASH_DATA));
    Data->Id    = Value;
    Data->Count = 1;
    HASH_ADD_INT(t, Id, Data);
  } else {
    Data->Count++;
  }
  return Data->Count;
}

int Dfs (struct TreeNode* root) {
  int  Value;
  int  Freq;
  int  FreqLeft;
  int  FreqRight;

  if (root == NULL) {
    return 0;
  }
  Value = Dfs (root->left) + Dfs (root->right) + root->val;
  Freq = AddValue (Value);
  if (Freq > mMaxFreq) {
    mMaxFreq = Freq;
  }
  return Value;
}
//
// Given the root of a binary tree, return the most frequent subtree sum. If there is a
//   tie, return all the values with the highest frequency in any order.
//
// The subtree sum of a node is defined as the sum of all the node values formed by the
// subtree rooted at that node (including the node itself).
//
// Runtime: 16 ms
// Memory Usage: 20.6 MB
//
int* findFrequentTreeSum(struct TreeNode* root, int* returnSize){
  HASH_DATA   *Data;
  HASH_DATA   *Temp;
  int         MaxFreq;
  int         BaseSize;
  int         UsedSize;
  int         *ReturnBffer;

  t = NULL;
  mMaxFreq = 0;
  Dfs (root);
  UsedSize = 0;
  BaseSize = 4;
  ReturnBffer = malloc (BaseSize * sizeof (int));
  HASH_ITER(hh, t, Data, Temp) {
    if (Data->Count == mMaxFreq) {
      if (BaseSize == UsedSize) {
        BaseSize *= 2;
        ReturnBffer = realloc (ReturnBffer, BaseSize * sizeof (int));
      }
      ReturnBffer[UsedSize++] = Data->Id;
    }
    HASH_DEL(t, Data);
    free(Data);
  }
  *returnSize = UsedSize;
  return ReturnBffer;
}
#endif

#if 1

int          mRecord[10000];
int          mUsedSize;

int Dfs (struct TreeNode* root) {
  int  Value;
  int  Freq;
  int  FreqLeft;
  int  FreqRight;

  if (root == NULL) {
    return 0;
  }
  Value = Dfs (root->left) + Dfs (root->right) + root->val;
  mRecord[mUsedSize++] = Value;
  return Value;
}

int cmp(const void *a, const void *b)
{
 return *(int *)a - *(int *)b;
}
//
// Given the root of a binary tree, return the most frequent subtree sum. If there is a
//   tie, return all the values with the highest frequency in any order.
//
// The subtree sum of a node is defined as the sum of all the node values formed by the
// subtree rooted at that node (including the node itself).
//
// Runtime: 8 ms
// Memory Usage: 9.4 MB
//
int* findFrequentTreeSum(struct TreeNode* root, int* returnSize){
  int         MaxFreq;
  int         CurFreq;
  int         Index;
  int         BaseSize;
  int         UsedSize;
  int         *ReturnBffer;

  mUsedSize = 0;
  Dfs (root);

  qsort (mRecord, mUsedSize, sizeof (int), cmp);

  MaxFreq = 1;
  CurFreq = 1;
  for (Index = 1; Index < mUsedSize; Index++) {
    if (mRecord[Index] == mRecord[Index - 1]) {
      CurFreq++;
      if (CurFreq > MaxFreq) {
        MaxFreq = CurFreq;
      }
    } else {
      CurFreq = 1;
    }
  }

  if (MaxFreq == 1) {
   ReturnBffer = malloc (mUsedSize * sizeof (int));
   memcpy (ReturnBffer, mRecord, mUsedSize * sizeof (int));
   *returnSize = mUsedSize;
   return ReturnBffer;
  }

  UsedSize = 0;
  BaseSize = 4;
  CurFreq  = 1;
  ReturnBffer = malloc (BaseSize * sizeof (int));
  for (Index = 1; Index < mUsedSize; Index++) {
    if (mRecord[Index] == mRecord[Index - 1]) {
      CurFreq++;
    } else {
      if (CurFreq == MaxFreq) {
        if (BaseSize == UsedSize) {
          BaseSize *= 2;
          ReturnBffer = realloc (ReturnBffer, BaseSize * sizeof (int));
        }
        ReturnBffer[UsedSize++] = mRecord[Index - 1];
      }
      CurFreq = 1;
    }
  }
  if (CurFreq == MaxFreq) {
    if (BaseSize == UsedSize) {
      BaseSize *= 2;
      ReturnBffer = realloc (ReturnBffer, BaseSize * sizeof (int));
    }
    ReturnBffer[UsedSize++] = mRecord[Index - 1];
  }
  *returnSize = UsedSize;
  return ReturnBffer;
}
#endif


//
// Example 1:
//
//
// Input: root = [5,2,-3]
// Output: [2,-3,4]
// Example 2:
//
//
// Input: root = [5,2,-5]
// Output: [2]
//
main (
  void
  )
{
  struct TreeNode  *root;
  int              ReturnSize;
  int              *ReturnBuffer;

  root = newNode (5);
  root->left  = newNode (2);
  root->right = newNode (-3);
  ReturnBuffer = findFrequentTreeSum (root, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);

  root = newNode (5);
  root->left  = newNode (2);
  root->right = newNode (-5);
  ReturnBuffer = findFrequentTreeSum (root, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);

}