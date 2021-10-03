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
//
// Given the root of a complete binary tree, return the number of the nodes in the tree.
//
// According to Wikipedia, every level, except possibly the last, is completely filled in a
// complete binary tree, and all nodes in the last level are as far left as possible. It can
// have between 1 and 2h nodes inclusive at the last level h.
//
// Design an algorithm that runs in less than O(n) time complexity.
//
// Input: root = [1,2,3,4,5,6]
// Output: 6
//
// Input: root = []
// Output: 0
//
// Input: root = [1]
// Output: 1
//
// Runtime: 24 ms
// Memory Usage: 16.7 MB
//
int countNodes(struct TreeNode* root){
  //
  // Because the question restricts the input tree must be complete binary tree. It should be have a method to reduce search time by
  // using this restriction.
  // TODO: Study the code in LeetCode.
  //
  if (root == NULL) {
    return 0;
  }
  return 1 + countNodes(root->left) + countNodes(root->right);
}

int
main (
  void
  )
{
  struct TreeNode  *Head;

  Head = newNode (1);
  Head->left  = newNode (2);
  Head->right = newNode (3);
  Head->left->left  = newNode (4);
  Head->left->right = newNode (5);
  Head->right->left = newNode (6);
  printf ("The Node count is %d\n", countNodes (Head));
  Head = newNode (1);
  printf ("The Node count is %d\n", countNodes (Head));
  printf ("The Node count is %d\n", countNodes (NULL));

}



