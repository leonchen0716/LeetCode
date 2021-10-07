#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>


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
// Given a binary tree, find the lowest common ancestor (LCA) of two given nodes in the tree.
//
// According to the definition of LCA on Wikipedia: ¡§The lowest common ancestor is defined
// between two nodes p and q as the lowest node in T that has both p and q as descendants
// (where we allow a node to be a descendant of itself).¡¨
//
// Input: root = [3,5,1,6,2,0,8,null,null,7,4], p = 5, q = 1
// Output: 3
// Explanation: The LCA of nodes 5 and 1 is 3.
//
// Input: root = [3,5,1,6,2,0,8,null,null,7,4], p = 5, q = 4
// Output: 5
// Explanation: The LCA of nodes 5 and 4 is 5, since a node can be a descendant of itself according to the LCA definition.
//
// Input: root = [1,2], p = 1, q = 2
// Output: 1
//
// Runtime: 20 ms
// Memory Usage: 18.7 MB
//
struct TreeNode* lowestCommonAncestor(struct TreeNode* root, struct TreeNode* p, struct TreeNode* q) {
  struct TreeNode *Left;
  struct TreeNode *Right;

  //
  // The p and q must exists in the tree, we can use this point to implement the solution.
  // 1. Once we found the node of either p or q found, we can stop parsing child tree.
  //    In this situation, another node may locate in the sub-tree. In this case, the
  //    lowest common ancestor should be this node.
  // 2. If we can find p, q in right and left tree, then the lowest common ancestor should be
  //    the node.
  // 3. After returning the level, only the left or right will not be NULL. (as least one is not NULL.
  //    and it is the lowest common ancestor).
  //

  if (root == NULL || p == root || q == root) {
    return root;
  }

  Left = lowestCommonAncestor(root->left, p, q);
  Right = lowestCommonAncestor(root->right, p , q);
  if (Left != NULL && Right != NULL) {
    return root;
  }
  return Left != NULL ? Left : Right;
}
int
main (
  void
  )
{
  struct TreeNode   *Head;

  Head = newNode (3);
  Head->left = newNode (5);
  Head->right = newNode (1);
  Head->left->left = newNode (6);
  Head->left->right = newNode (2);
  Head->right->left = newNode (0);
  Head->right->right = newNode (8);
  Head->left->right->left = newNode (7);
  Head->left->right->right = newNode (4);
  printf ("The value is %d\n", lowestCommonAncestor (Head, Head->left, Head->right)->val);
  printf ("The value is %d\n", lowestCommonAncestor (Head, Head->left, Head->left->right->right)->val);
  Head = newNode (1);
  Head->left = newNode (2);
  printf ("The value is %d\n", lowestCommonAncestor (Head, Head, Head->left)->val);


}



