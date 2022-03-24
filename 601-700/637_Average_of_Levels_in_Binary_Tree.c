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


/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     struct ListNode *next;
 * };
 */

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

void InOrder2(struct TreeNode *root, int Deepth) {
    if(root != NULL)
    {
        InOrder2(root->left, Deepth + 1);
        printf("The deepth is %d and the value is %d\n", Deepth, root->val);
        InOrder2(root->right,Deepth + 1);
    }
}

void PrintInorder (struct TreeNode *root) {
  printf ("\n");
  InOrder2 (root, 0);
  printf ("\n");
}


void
PrintArray (double  *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %llf", matrix[Row]);
  }
  printf ("\n");
}

long long  mValue[10000];
int  mCount[10000];

int mCaptible;
int mUsed;

void Dfs (struct TreeNode* root, int Depth) {
  if (root == NULL) {
    return;
  }
  if (Depth + 1 > mUsed) {
    mValue[Depth] = 0;
    mCount[Depth] = 0;
    mUsed = Depth + 1;
  }
  mValue[Depth] += root->val;
  mCount[Depth]++;
  Dfs (root->left, Depth + 1);
  Dfs (root->right, Depth + 1);
}
//
// Given the root of a binary tree, return the average value of the
// nodes on each level in the form of an array. Answers within 10-5
// of the actual answer will be accepted.
//
// Runtime: 11 ms
// Memory Usage: 10.1 MB
//
double* averageOfLevels(struct TreeNode* root, int* returnSize){
  double *RetBuffer;
  int    Index;

  mUsed = 0;
  Dfs (root, 0);
  RetBuffer = malloc (mUsed * sizeof (double));
  for (Index = 0; Index < mUsed; Index++) {
    RetBuffer[Index] = (double)mValue[Index] / mCount[Index];
  }
  *returnSize = mUsed;
  return RetBuffer;
}
//
// Example 1:
// Input: root = [3,9,20,null,null,15,7]
// Output: [3.00000,14.50000,11.00000]
// Explanation: The average value of nodes on level 0 is 3, on level 1 is 14.5, and on level 2 is 11.
// Hence return [3, 14.5, 11].
//
// Example 2:
// Input: root = [3,9,20,15,7]
// Output: [3.00000,14.50000,11.00000]
//
void
main (
  void
  )
{
  struct TreeNode* Root;
  int              ReturnSize;
  double           *RetBuffer;

  Root = newNode (3);
  Root->left = newNode (9);
  Root->right = newNode (20);
  Root->right->left = newNode (15);
  Root->right->right = newNode (7);

  RetBuffer = averageOfLevels (Root, &ReturnSize);
  PrintArray (RetBuffer, ReturnSize);

  Root = newNode (3);
  Root->left = newNode (9);
  Root->right = newNode (20);
  Root->left->left = newNode (15);
  Root->left->right = newNode (7);
  RetBuffer = averageOfLevels (Root, &ReturnSize);
  PrintArray (RetBuffer, ReturnSize);
}