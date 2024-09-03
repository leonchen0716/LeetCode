#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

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
#if 0
//
// Given a binary search tree (BST), find the lowest common ancestor (LCA) of two given nodes in the BST.
//
// According to the definition of LCA on Wikipedia: ¡§The lowest common ancestor is defined between two nodes p
// and q as the lowest node in T that has both p and q as descendants (where we allow a node to be a
// descendant of itself).¡¨
//
// Input: root = [6,2,8,0,4,7,9,null,null,3,5], p = 2, q = 8
// Output: 6
// Explanation: The LCA of nodes 2 and 8 is 6.
//
// Input: root = [6,2,8,0,4,7,9,null,null,3,5], p = 2, q = 4
// Output: 2
// Explanation: The LCA of nodes 2 and 4 is 2, since a node can be a descendant of itself according
// to the LCA definition.
//
// Input: root = [2,1], p = 2, q = 1
// Output: 2
//
// Runtime: 40 ms
// Memory Usage: 28.9 MB
//
struct TreeNode* lowestCommonAncestor(struct TreeNode* root, struct TreeNode* p, struct TreeNode* q) {
  struct TreeNode* Node;

  //
  // binary search tree version.....
  //
  Node = root;
  while (true) {
    if (Node->val > p->val && Node->val > q->val) {
      Node = Node->left;
    } else if (Node->val < p->val && Node->val < q->val) {
      Node = Node->right;
    } else {
      break;
    }
  }
  return Node;

}
#endif
//
// Given a binary search tree (BST), find the lowest common ancestor (LCA) of two given nodes in the BST.
//
// According to the definition of LCA on Wikipedia: ¡§The lowest common ancestor is defined between two nodes p
// and q as the lowest node in T that has both p and q as descendants (where we allow a node to be a
// descendant of itself).¡¨
//
// Input: root = [6,2,8,0,4,7,9,null,null,3,5], p = 2, q = 8
// Output: 6
// Explanation: The LCA of nodes 2 and 8 is 6.
//
// Input: root = [6,2,8,0,4,7,9,null,null,3,5], p = 2, q = 4
// Output: 2
// Explanation: The LCA of nodes 2 and 4 is 2, since a node can be a descendant of itself according
// to the LCA definition.
//
// Input: root = [2,1], p = 2, q = 1
// Output: 2
//
// Runtime: 40 ms
// Memory Usage: 28.9 MB
//
struct TreeNode* lowestCommonAncestor(struct TreeNode* root, struct TreeNode* p, struct TreeNode* q) {

  if (root->val > p->val && root->val > q->val) {
    return lowestCommonAncestor (root->left, p, q);
  } else if (root->val < p->val && root->val < q->val) {
    return lowestCommonAncestor (root->right, p, q);
  }
  return root;;

}


void
main (
  void
  )
{
  struct TreeNode  *Head;

  Head = newNode (6);
  Head->left = newNode (2);
  Head->right = newNode (8);
  Head->left->left  = newNode (0);
  Head->left->right = newNode (4);
  Head->right->left  = newNode (7);
  Head->right->right = newNode (9);
  printf ("Is lowestCommonAncestor ? %d\n", lowestCommonAncestor (Head, Head->left, Head->right)->val);
  printf ("Is lowestCommonAncestor ? %d\n", lowestCommonAncestor (Head, Head->left, Head->left->right)->val);


  Head = newNode (2);
  Head->left = newNode (1);
  printf ("Is lowestCommonAncestor ? %d\n", lowestCommonAncestor (Head, Head, Head->left)->val);

}



