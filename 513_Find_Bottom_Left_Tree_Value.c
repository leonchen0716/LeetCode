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


void Dfs (struct TreeNode* root, int Level, int *MaxLevel, int *Ret) {
  if (root == NULL) {
    return;
  }
  if (Level > *MaxLevel) {
    *MaxLevel = Level;
    *Ret      = root->val;
  }
  Dfs (root->left,  Level + 1, MaxLevel, Ret);
  Dfs (root->right, Level + 1, MaxLevel, Ret);
}
//
// Given the root of a binary tree, return the leftmost value in the last row of the tree.
//
// Runtime: 7 ms
// Memory Usage: 9 MB
//
int findBottomLeftValue(struct TreeNode* root){
  int MaxLevel;
  int Ret;

  MaxLevel = 0;
  Ret = root->val;
  Dfs (root, 0, &MaxLevel, &Ret);

  return Ret;
}
//
// Example 1:
//
//
// Input: root = [2,1,3]
// Output: 1
// Example 2:
//
//
// Input: root = [1,2,3,4,null,5,6,null,null,7]
// Output: 7
//
main (
  void
  )
{
  struct TreeNode     *Root;

  Root        = newNode (2);
  Root->left  = newNode (1);
  Root->right = newNode (3);
  printf ("findBottomLeftValue %d\n", findBottomLeftValue (Root));
  Root               = newNode (1);
  Root->left         = newNode (2);
  Root->right        = newNode (3);
  Root->left->left   = newNode (4);
  Root->right->left  = newNode (5);
  Root->right->right = newNode (6);
  Root->right->left->left  = newNode (7);
  Root->right->left->right  = newNode (8);

  printf ("findBottomLeftValue %d\n", findBottomLeftValue (Root));

}