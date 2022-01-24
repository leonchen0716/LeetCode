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

void RevertDfs (struct TreeNode* root, int *Sum) {
  if (root == NULL) {
    return;
  }
  RevertDfs (root->right, Sum);
  root->val += *Sum;
  *Sum = root->val;
  RevertDfs (root->left, Sum);

}

//
// Given the root of a Binary Search Tree (BST), convert it to a Greater Tree such that
// every key of the original BST is changed to the original key plus the sum of all keys greater than the original key in BST.
//
// As a reminder, a binary search tree is a tree that satisfies these constraints:
//
// The left subtree of a node contains only nodes with keys less than the node's key.
// The right subtree of a node contains only nodes with keys greater than the node's key.
// Both the left and right subtrees must also be binary search trees.
//
// Runtime: 33 ms
// Memory Usage: 13.7 MB
//
struct TreeNode* convertBST(struct TreeNode* root){
  //
  //  Since this is a BST, we can do a reverse inorder traversal to traverse the nodes of the tree
  //  in descending order. In the process, we keep track of the running sum of all nodes which we
  //  have traversed thus far.
  //

  int   Sum;

  Sum = 0;
  RevertDfs (root, &Sum);
  return root;

}
//
//Example 1:
//
//
//Input: root = [4,1,6,0,2,5,7,null,null,null,3,null,null,null,8]
//Output: [30,36,21,36,35,26,15,null,null,null,33,null,null,null,8]
//Example 2:
//
//Input: root = [0,null,1]
//Output: [1,null,1]
//
void
main (
  void
  )
{
  struct TreeNode* Root;

  Root = newNode (4);
  Root->left  = newNode (1);
  Root->right = newNode (6);
  Root->left->left    = newNode (0);
  Root->left->right   = newNode (2);
  Root->right->left   = newNode (5);
  Root->right->right  = newNode (7);
  Root->left->right->right = newNode (3);
  Root->right->right->right  = newNode (8);
  InOrder2 (Root, 0);
  convertBST (Root);
  InOrder2 (Root, 0);

}