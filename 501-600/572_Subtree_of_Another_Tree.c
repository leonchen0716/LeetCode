#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

/* Helper function that allocates a new node with the given key and
    NULL left and right pointers. */
struct TreeNode* newNode(int val)
{
    struct TreeNode* node = (struct TreeNode*) malloc(sizeof(struct TreeNode));
    node->val   = val;
    node->left   = NULL;
    node->right  = NULL;
    return(node);
}

bool IsSame (struct TreeNode* Root, struct TreeNode* SubRoot) {
  if (Root == NULL && SubRoot == NULL) {
    return true;
  }
  if (Root == NULL || SubRoot == NULL) {
    return false;
  }
  if (Root->val != SubRoot->val) {
    return false;
  }
  return IsSame (Root->left, SubRoot->left) && IsSame (Root->right, SubRoot->right);
}

//
// Given the roots of two binary trees root and subRoot, return true if there is a
//   subtree of root with the same structure and node values of subRoot and false
//   otherwise.
//
// A subtree of a binary tree tree is a tree that consists of a node in tree and
// all of this node's descendants. The tree tree could also be considered as a
// subtree of itself.
//
// Runtime: 43 ms
// Memory Usage: 11.2 MB
//
bool isSubtree(struct TreeNode* root, struct TreeNode* subRoot){

  if (root == NULL) {
    return false;
  }
  if (IsSame (root, subRoot)) {
    return true;
  }
  return isSubtree (root->left, subRoot) || isSubtree (root->right, subRoot);
}
//
// Example 1:
// Input: root = [3,4,5,1,2], subRoot = [4,1,2]
// Output: true
//
// Example 2:
// Input: root = [3,4,5,1,2,null,null,null,null,0], subRoot = [4,1,2]
// Output: false
//
void
main (
  void
  )
{
  struct TreeNode  *Root1;
  struct TreeNode  *Root2;

  Root1 = newNode (3);
  Root1->left  = newNode (4);
  Root1->right = newNode (5);
  Root1->left->left  = newNode (1);
  Root1->left->right = newNode (2);

  Root2 = newNode (4);
  Root2->left  = newNode (1);
  Root2->right = newNode (2);

  printf ("The isSubtree is %d\n", isSubtree (Root1, Root2));

  Root1->left->right->left = newNode (0);

  printf ("The isSubtree is %d\n", isSubtree (Root1, Root2));
}
