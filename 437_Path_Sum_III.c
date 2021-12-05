#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "uthash.h"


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

int PathSumHelper (struct TreeNode* root, int targetSum, bool Continuos) {
  int  Num;


  if (root == NULL) {
    return 0;
  }
  Num = 0;

  if (targetSum == root->val) {
    Num++;
  }

  Num += PathSumHelper (root->left, targetSum - root->val, true);
  Num += PathSumHelper (root->right, targetSum - root->val, true);
  if (!Continuos) {
    Num += PathSumHelper (root->left, targetSum, false);
    Num += PathSumHelper (root->right, targetSum, false);
  }
  return Num;
}

//
// Given the root of a binary tree and an integer targetSum, return the number
// of paths where the sum of the values along the path equals targetSum.
//
// The path does not need to start or end at the root or a leaf, but it must go
// downwards (i.e., traveling only from parent nodes to child nodes).
//
// Runtime: 20 ms
// Memory Usage: 8.1 MB
//
int pathSum(struct TreeNode* root, int targetSum){
  //
  // Two levels recursion solution
  //
  return PathSumHelper (root, targetSum, false);
}
//
// Input: root = [10,5,-3,3,2,null,11,3,-2,null,1], targetSum = 8
// Output: 3
// Explanation: The paths that sum to 8 are shown.
// Example 2:
//
// Input: root = [5,4,8,11,null,13,4,7,2,null,null,5,1], targetSum = 22
// Output: 3
//
void
main (
  void
  )
{
  struct TreeNode *Head;

  Head = newNode (10);
  Head->left  = newNode (5);
  Head->right = newNode (-3);
  Head->left->left  = newNode (3);
  Head->left->right  = newNode (2);
  Head->right->right = newNode (11);
  Head->left->left->left  = newNode (3);
  Head->left->left->right  = newNode (-2);
  Head->left->right->right  = newNode (1);
  printf ("the pathSum is %d\n", pathSum (Head, 8));

  Head = newNode (5);
  Head->left  = newNode (4);
  Head->right = newNode (8);
  Head->left->left  = newNode (11);
//  Head->left->right  = newNode (2);
  Head->right->left = newNode (13);
  Head->right->right = newNode (4);
  Head->left->left->left  = newNode (7);
  Head->left->left->right  = newNode (2);
//  Head->left->right->right  = newNode (1);
  Head->right->left->left  = newNode (5);
  Head->right->left->right  = newNode (1);
  printf ("the pathSum is %d\n", pathSum (Head, 22));
}
