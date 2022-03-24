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
// You are given the root of a binary search tree (BST) and an integer val.
//
// Find the node in the BST that the node's value equals val and return the subtree rooted
// with that node. If such a node does not exist, return null.
//
// Runtime: 20 ms
// Memory Usage: 15.3 MB
//
struct TreeNode* searchBST(struct TreeNode* root, int val){

  while (root != NULL) {
    if (val == root->val) {
      return root;
    }
    if (val > root->val) {
      root = root->right;
    } else {
      root = root->left;
    }
  }

  return NULL;
}
//
// Example 1:
//
//
// Input: root = [4,2,7,1,3], val = 2
// Output: [2,1,3]
// Example 2:
//
//
// Input: root = [4,2,7,1,3], val = 5
// Output: []
//
void
main (
  void
  )
{
  struct TreeNode  *Root;
  struct TreeNode  *Node;


  Root = newNode (4);
  Root->left = newNode (2);
  Root->right = newNode (7);
  Root->left->left = newNode (1);
  Root->left->right = newNode (3);

  printf ("Found value in BST ? \"%s\"\n", searchBST (Root, 2) == NULL ? "False" : "True");
  printf ("Found value in BST ? \"%s\"\n", searchBST (Root, 5) == NULL ? "False" : "True");

}


