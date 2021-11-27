#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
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

void PreOrder (struct TreeNode* root, int *Sum, bool Left) {
  if (root == NULL) {
    return;
  }
  if (Left && root->left == NULL && root->right == NULL) {
    *Sum += root->val;
    return;
  }
  PreOrder (root->left, Sum,  true);
  PreOrder (root->right, Sum, false);
}

//
// Given the root of a binary tree, return the sum of all left leaves.
//
// Runtime: 0 ms
// Memory Usage: 6.3 MB
//
int sumOfLeftLeaves(struct TreeNode* root){
  int  Sum;
  Sum = 0;
  PreOrder (root, &Sum, false);
  return Sum;
}
//
// Input: root = [3,9,20,null,null,15,7]
// Output: 24
// Explanation: There are two left leaves in the binary tree, with values 9 and 15 respectively.
// Example 2:
//
// Input: root = [1]
// Output: 0
//
void
main (
  void
  )
{
  struct TreeNode  *root;

  root = newNode (3);
  root->left  = newNode (9);
  root->right = newNode (20);
  root->right->left  = newNode (15);
  root->right->right = newNode (20);
  printf ("sumOfLeftLeaves is %d\n", sumOfLeftLeaves (root));
  root = newNode (1);
  printf ("sumOfLeftLeaves is %d\n", sumOfLeftLeaves (root));
}