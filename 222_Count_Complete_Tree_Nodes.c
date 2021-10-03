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
  // Runtime: 24 ms
  // Memory Usage: 16.7 MB
  //
#if 0
  //
  // Runtime: 24 ms
  // Memory Usage: 16.7 MB
  //
  if (root == NULL) {
    return 0;
  }
  return 1 + countNodes(root->left) + countNodes(root->right);
#endif
#if 0
  //
  // Code copied from Leetcode and it uses the complete binary tree to calculate the nodes in
  // the highest level.
  //
  // Runtime: 24 ms
  // Memory Usage: 16.7 MB
  //
  if (!root) return 0;
  int level;
  struct TreeNode *cur = root->left;
  for (level = 0; cur; level++) cur = cur->left;
  struct TreeNode *p = root;
  for (int i = 0; i < level; i++) p = p->right;
  if (p) return (1 << level + 1) - 1;
  //
  // using binary search to find actual nodes in the last level.
  //
  int count = (1 << level) - 1;
  cur = root;
  for (; level; level--) {
      p = cur->left;
      for (int i = 0; i < level - 1; i++) p = p->right;
      if (p) {
          count += 1 << level - 1;
          cur = cur->right;
      } else {
          cur = cur->left;
      }
  }
  return count;

#endif
  //
  //Runtime: 24 ms
  //Memory Usage: 17 MB
  //
  int              Deepth;
  int              RDeepth;
  struct TreeNode  *Node;
  struct TreeNode  *RNode;
  struct TreeNode  *Cur;
  int              CurDep;
  int              Count;
  int              Index;

  if (root == NULL) {
    return 0;
  }

  //
  // calculate tree deepth first.
  //
  Deepth = 0;
  Node  = root;
  while (Node != NULL) {
    Deepth++;
    Node = Node->left;
  }

  RDeepth = 0;
  Node  = root;
  while (Node != NULL) {
    RDeepth++;
    Node = Node->right;
  }
  if (Deepth == RDeepth) {
    return (1 << Deepth) - 1;
  }
  //
  // calculate nodes in the highest level.
  //
  Node = root;
  Count = 0;
  for (CurDep = Deepth - 1; CurDep > 0; CurDep--) {
     Cur = Node->left;
     for (Index = 0; Index < CurDep - 1; Index++) {
       Cur = Cur->right;
     }
     if (Cur != NULL) {
       Count += (1 << (CurDep - 1));
       Node = Node->right;
     } else {
       Node = Node->left;
     }
  }
  return (1 << (Deepth - 1)) - 1 +  Count;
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



