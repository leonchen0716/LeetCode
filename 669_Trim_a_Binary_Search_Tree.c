#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <limits.h>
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

//
//Given the root of a binary search tree and the lowest and highest boundaries as low and high,
//trim the tree so that all its elements lies in [low, high]. Trimming the tree should not change the
//relative structure of the elements that will remain in the tree (i.e., any node's descendant should
//remain a descendant). It can be proven that there is a unique answer.
//
//Return the root of the trimmed binary search tree. Note that the root may change depending on the given bounds.
//
// Runtime: 19 ms
// Memory Usage: 10.7 MB
//
struct TreeNode* trimBST(struct TreeNode* root, int low, int high){

  if (root == NULL) {
    return NULL;
  }
  if (root->val < low) {
    return trimBST (root->right, low, high);
  }
  if (root->val > high) {
    return trimBST (root->left, low, high);
  }
  root->left  = trimBST (root->left,  low, high);
  root->right = trimBST (root->right, low, high);

  return root;
}

//
// Example 1:
//
//
// Input: root = [1,0,2], low = 1, high = 2
// Output: [1,null,2]
// Example 2:
//
//
// Input: root = [3,0,4,null,2,null,null,1], low = 1, high = 3
// Output: [3,2,null,1]
//
void
main (
  void
  )
{

  struct TreeNode *Root;

  Root = newNode (1);
  Root->left  = newNode (0);
  Root->right = newNode (2);
  PrintInorder (Root);
  Root = trimBST (Root, 1, 2);
  PrintInorder (Root);

  Root = newNode (3);
  Root->left  = newNode (0);
  Root->right = newNode (4);
  Root->left->right  = newNode (2);
  Root->left->right->left  = newNode (1);
  PrintInorder (Root);
  Root = trimBST (Root, 1, 3);
  PrintInorder (Root);
}


