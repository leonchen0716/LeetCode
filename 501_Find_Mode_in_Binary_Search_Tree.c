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

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}

int  *mQueue;
int  mUsedSize;
int  mCurFreq;
int  mMaxFreq;
int  mPreVal;


void FindModeHelper (struct TreeNode* Root) {
  if (Root == NULL) {
    return;
  }
  FindModeHelper (Root->left);
  if (mPreVal == Root->val) {
    mCurFreq++;
  } else {
    mCurFreq = 1;
  }
  if (mCurFreq == mMaxFreq) {
    mQueue[mUsedSize++] = Root->val;
  } else if (mCurFreq > mMaxFreq) {
    mUsedSize = 1;
    mMaxFreq = mCurFreq;
    mQueue[0] = Root->val;
  }

  mPreVal = Root->val;
  FindModeHelper (Root->right);
}
//
// Given the root of a binary search tree (BST) with duplicates,
// return all the mode(s) (i.e., the most frequently occurred element) in it.
//
// If the tree has more than one mode, return them in any order.
//
// Assume a BST is defined as follows:
//
// The left subtree of a node contains only nodes with keys less than or equal to the node's key.
// The right subtree of a node contains only nodes with keys greater than or equal to the node's key.
// Both the left and right subtrees must also be binary search trees.
//
// Runtime: 8 ms
// Memory Usage: 10.2 MB
//
int* findMode(struct TreeNode* root, int* returnSize){

  mQueue    = malloc (10000 * sizeof (int));
  mUsedSize = 0;
  mCurFreq  = 0;
  mMaxFreq  = 0;
  mPreVal   = INT_MIN;

  FindModeHelper (root);

  *returnSize = mUsedSize;
  return mQueue;
}
//
//
// Example 1:
//
// Input: root = [1,null,2,2]
// Output: [2]
// Example 2:
//
// Input: root = [0]
// Output: [0]
//
void
main (
  void
  )
{
  struct TreeNode  *root;
  int              ReturnSize;
  int              *ReturnBuffer;

  root = newNode (1);
  root->right = newNode (2);
  root->right->left = newNode (2);

  ReturnBuffer = findMode (root, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);

  root = newNode (0);

  ReturnBuffer = findMode (root, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
}



