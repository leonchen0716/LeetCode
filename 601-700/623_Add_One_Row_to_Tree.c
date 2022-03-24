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

struct TreeNode* Dfs (struct TreeNode* Node, int Value, int Depth, bool Left) {
  struct TreeNode* NewNode;

  if (Depth == 1) {
    NewNode = newNode (Value);
    if (Left) {
      NewNode->left  = Node;
    } else {
      NewNode->right = Node;
    }
    return NewNode;
  }
  if (Node == NULL) {
    return NULL;
  }
  Node->left  = Dfs (Node->left, Value,  Depth -1, true);
  Node->right = Dfs (Node->right, Value, Depth -1, false);

  return Node;
}

//
//
// Given the root of a binary tree and two integers val and depth, add a row of nodes with value
// val at the given depth depth.
//
// Note that the root node is at depth 1.
//
// The adding rule is:
//
// Given the integer depth, for each not null tree node cur at the depth depth - 1, create two tree
// nodes with value val as cur's left subtree root and right subtree root.
// cur's original left subtree should be the left subtree of the new left subtree root.
// cur's original right subtree should be the right subtree of the new right subtree root.
// If depth == 1 that means there is no depth depth - 1 at all, then create a tree node with value
// val as the new root of the whole original tree, and the original tree is the new root's left subtree.
//
struct TreeNode* addOneRow(struct TreeNode* root, int val, int depth){

  return Dfs (root, val, depth, true);
}
//
//Example 1:
//Input: root = [4,2,6,3,1,5], val = 1, depth = 2
//Output: [4,1,1,2,null,null,6,3,1,5]
//
//Example 2:
//Input: root = [4,2,null,3,1], val = 1, depth = 3
//Output: [4,2,null,1,1,3,null,null,1]

void
main (
  void
  )
{
  struct TreeNode*   Root;

  Root = newNode (4);
  Root->left  = newNode (2);
  Root->right = newNode (6);
  Root->left->left   = newNode (3);
  Root->left->right  = newNode (1);
  Root->right->left  = newNode (5);
  PrintInorder (Root);
  Root = addOneRow (Root, 1, 2);
  PrintInorder (Root);
}