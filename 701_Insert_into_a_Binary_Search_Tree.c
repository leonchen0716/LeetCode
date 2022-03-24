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

//
// You are given the root node of a binary search tree (BST) and a value to insert into the tree.
// Return the root node of the BST after the insertion. It is guaranteed that the new value does
// not exist in the original BST.
//
// Notice that there may exist multiple valid ways for the insertion, as long as the tree remains a
// BST after insertion. You can return any of them.
//
// Runtime: 87 ms
// Memory Usage: 22.7 MB
//
struct TreeNode* insertIntoBST(struct TreeNode* root, int val){
  struct TreeNode  *Node;

  if (root == NULL) {
    Node = calloc (1, sizeof (struct TreeNode));
    Node->val = val;
    return Node;
  }
  if (val < root->val) {
    root->left = insertIntoBST (root->left, val);
  } else {
    root->right = insertIntoBST (root->right, val);
  }
  return root;
}
//
// Example 1:
//
//
// Input: root = [4,2,7,1,3], val = 5
// Output: [4,2,7,1,3,5]
// Explanation: Another accepted tree is:
//
// Example 2:
//
// Input: root = [40,20,60,10,30,50,70], val = 25
// Output: [40,20,60,10,30,50,70,null,null,25]
// Example 3:
//
// Input: root = [4,2,7,1,3,null,null,null,null,null,null], val = 5
// Output: [4,2,7,1,3,5]
//
void
main (
  void
  )
{
  struct TreeNode  *Root;

  Root = newNode (4);
  Root->left  = newNode (2);
  Root->right = newNode (7);
  Root->left->left  = newNode (1);
  Root->left->right = newNode (3);

  PrintInorder (Root);
  Root = insertIntoBST (Root, 5);
  PrintInorder (Root);

  Root = newNode (40);
  Root->left  = newNode (20);
  Root->right = newNode (60);
  Root->left->left  = newNode (10);
  Root->left->right = newNode (30);
  Root->right->left  = newNode (50);
  Root->right->right = newNode (70);
  PrintInorder (Root);
  Root = insertIntoBST (Root, 25);
  PrintInorder (Root);

}


