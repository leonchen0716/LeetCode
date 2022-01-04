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

int  GetMaxDiameter (struct TreeNode* Root, int *MaxDiameter) {
  int  Left;
  int  Right;

  if (Root == 0) {
    return 0;
  }
  Left  = GetMaxDiameter (Root->left, MaxDiameter);
  Right = GetMaxDiameter (Root->right, MaxDiameter);
  if (*MaxDiameter < Left + Right) {
    *MaxDiameter = Left + Right;
  }
  if (Left > Right) {
    return Left + 1;
  }
  return Right + 1;

}

//
// Given the root of a binary tree, return the length of the diameter of the tree.
//
// The diameter of a binary tree is the length of the longest path between any two nodes
// in a tree. This path may or may not pass through the root.
//
// The length of a path between two nodes is represented by the number of edges between them.
//
// Runtime: 14 ms
// Memory Usage: 8 MB
//
int diameterOfBinaryTree(struct TreeNode* root){
  int  MaxDiameter;

  MaxDiameter = 0;
  GetMaxDiameter (root, &MaxDiameter);
  return MaxDiameter;
}
//
// Example 1:
//
//
// Input: root = [1,2,3,4,5]
// Output: 3
// Explanation: 3 is the length of the path [4,2,1,3] or [5,2,1,3].
// Example 2:
//
// Input: root = [1,2]
// Output: 1
//
void
main (
  void
  )
{
  struct TreeNode  *Root;

  Root = newNode(1);
  Root->left  = newNode(2);
  Root->right = newNode(3);
  Root->left->left  = newNode(4);
  Root->left->right  = newNode(5);
  PrintInorder (Root);

  printf ("The diameterOfBinaryTree is %d\n", diameterOfBinaryTree (Root));

  Root = newNode(1);
  Root->left  = newNode(2);
  PrintInorder (Root);

  printf ("The diameterOfBinaryTree is %d\n", diameterOfBinaryTree (Root));
}



