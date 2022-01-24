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

void MinDiffDfs (struct TreeNode* root, int *PreVal, int *MinDiff) {
  if (root == NULL) {
    return;
  }
  MinDiffDfs (root->left, PreVal, MinDiff);
//  printf ("MinDiff is %d, root->val is %d and *PreVal is %d\n", *MinDiff, root->val, *PreVal);
  if (*MinDiff > root->val - *PreVal) {
    *MinDiff = root->val - *PreVal;
  }
  *PreVal = root->val;
  MinDiffDfs (root->right, PreVal, MinDiff);
}

//
// Given the root of a Binary Search Tree (BST), return the minimum absolute
// difference between the values of any two different nodes in the tree.
//
int getMinimumDifference(struct TreeNode* root){

  // Since this is a BST, the inorder traversal of its nodes results in a sorted list of values.
  // Thus, the minimum absolute difference must occur in any adjacently traversed nodes.
  //
  // Restriction :The number of nodes in the tree is in the range [2, 104].
  //              0 <= Node.val <= 100000
  //
  // Therefore, set default PreVal as -100001 and MinDiff as 100001
  //
  int  PreVal;
  int  MinDiff;

  PreVal = -100001;
  MinDiff = 100001;
  MinDiffDfs (root, &PreVal, &MinDiff);
  return MinDiff;
}
//
// Example 1:
//
//
// Input: root = [4,2,6,1,3]
// Output: 1
// Example 2:
//
//
// Input: root = [1,0,48,null,null,12,49]
// Output: 1
//
main (
  void
  )
{
  struct TreeNode     *Root;
  int    ReturnSize;
  int    *ReturnBuffer;

  Root        = newNode (4);
  Root->left  = newNode (2);
  Root->right = newNode (6);
  Root->left->left  = newNode (1);
  Root->left->right = newNode (3);

  printf ("getMinimumDifference is %d\n", getMinimumDifference (Root));

  Root        = newNode (1);
  Root->left  = newNode (0);
  Root->right = newNode (48);
  Root->right->left = newNode (12);
  Root->right->right = newNode (49);

  printf ("getMinimumDifference is %d\n", getMinimumDifference (Root));

  Root        = newNode (7);
  Root->left  = newNode (0);
  Root->right = newNode (48);
  Root->right->left = newNode (12);
  Root->right->right = newNode (99);

  printf ("getMinimumDifference is %d\n", getMinimumDifference (Root));
}