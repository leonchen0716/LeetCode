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

int mMaxEdges;

int Dfs (struct TreeNode* Root) {
  int Left;
  int Right;
  int MaxLeft;
  int MaxRight;

  if (Root == NULL) {
    return 0;
  }
  Left     = Dfs (Root->left);
  Right    = Dfs (Root->right);
  MaxLeft  = 0;
  MaxRight = 0;
  if (Root->left != 0 && Root->val == Root->left->val) {
    MaxLeft = Left + 1;
  }
  if (Root->right != 0 && Root->val == Root->right->val) {
    MaxRight = Right + 1;
  }
  if (mMaxEdges < MaxLeft + MaxRight) {
    mMaxEdges = MaxLeft + MaxRight;
  }

  return MaxLeft > MaxRight ? MaxLeft : MaxRight;
}
//
// Given the root of a binary tree, return the length of the longest path, where each
// node in the path has the same value. This path may or may not pass through the root.
//
// The length of the path between two nodes is represented by the number of edges between them.
//
// Runtime: 137 ms
// Memory Usage: 51.2 MB
//
int longestUnivaluePath(struct TreeNode* root){

  mMaxEdges = 0;
  Dfs (root);

  return mMaxEdges;
}
//
// Example 1:
//
//
// Input: root = [5,4,5,1,1,5]
// Output: 2
// Example 2:
//
//
// Input: root = [1,4,5,4,4,5]
// Output: 2
//
void
main (
  void
  )
{
  struct TreeNode   *Root;

  Root = newNode (5);
  Root->left  = newNode (4);
  Root->right = newNode (5);
  Root->left->left  = newNode (1);
  Root->left->right= newNode (1);
  Root->right->left = newNode (5);
  printf ("longestUnivaluePath is %d\n", longestUnivaluePath (Root));

  Root = newNode (1);
  Root->left  = newNode (4);
  Root->right = newNode (5);
  Root->left->left  = newNode (4);
  Root->left->right= newNode (4);
  Root->right->left = newNode (5);
  printf ("longestUnivaluePath is %d\n", longestUnivaluePath (Root));
}
