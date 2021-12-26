#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"


struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

/* Helper function that allocates a new node with the given key and
    NULL left and right pointers. */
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

int mUsedSize;
int mTotalSize;
int *mRecord;

void Dfs (struct TreeNode* root, int Level) {
  int  Index;
  if (root == NULL) {
    return;
  }
  if (Level + 1 > mTotalSize) {
    mTotalSize *= 2;
    mRecord = realloc (mRecord, mTotalSize * sizeof (int));
    for (Index = mUsedSize; Index < mTotalSize; Index++) {
      mRecord[Index] = INT_MIN;
    }
  }
  if (mUsedSize < Level + 1) {
    mUsedSize = Level + 1;
  }

  if (mRecord[Level] < root->val) {
    mRecord[Level] = root->val;
  }
  Dfs (root->left,  Level + 1);
  Dfs (root->right, Level + 1);
}
//
// Given the root of a binary tree, return an array of the largest value in each row of the tree (0-indexed).
//
// Runtime: 4 ms
// Memory Usage: 9.4 MB
//
int* largestValues(struct TreeNode* root, int* returnSize){
  int Index;


  mUsedSize = 0;
  mTotalSize = 10;
  mRecord = malloc (mTotalSize * sizeof (int));
  for (Index = 0; Index < mTotalSize; Index++) {
    mRecord[Index] = INT_MIN;
  }
  Dfs (root, 0);

  *returnSize = mUsedSize;
  return mRecord;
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

//
// Example 1:
//
//
// Input: root = [1,3,2,5,3,null,9]
// Output: [1,3,9]
// Example 2:
//
// Input: root = [1,2,3]
// Output: [1,3]
//
main (
  void
  )
{
  struct TreeNode     *Root;
  int    ReturnSize;
  int    *ReturnBuffer;

  Root        = newNode (1);
  Root->left  = newNode (3);
  Root->right = newNode (2);
  Root->left->left  = newNode (5);
  Root->left->right = newNode (3);
  Root->right->right = newNode (9);

  ReturnBuffer = largestValues (Root, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);

  Root        = newNode (1);
  Root->left  = newNode (2);
  Root->right = newNode (3);
  ReturnBuffer = largestValues (Root, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
}