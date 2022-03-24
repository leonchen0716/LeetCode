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

#if 0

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

void Dfs (struct TreeNode* Root1, struct TreeNode* Root2, struct TreeNode **Parent, bool Left){
  struct TreeNode *Root;
  struct TreeNode *Root1Left;
  struct TreeNode *Root1Right;
  struct TreeNode *Root2Left;
  struct TreeNode *Root2Right;
  int              Value;

  if (Root1 == NULL &&  Root2 == NULL) {
    return;
  }
  Root = newNode ((Root1 != NULL ? Root1->val : 0) + (Root2 != NULL ? Root2->val : 0));
  if (*Parent == NULL) {
   *Parent = Root;
  } else {
    if (Left) {
     (*Parent)->left = Root;
    } else {
     (*Parent)->right = Root;
    }
  }
  Root1Left  = Root1 == NULL ? NULL : Root1->left;
  Root1Right = Root1 == NULL ? NULL : Root1->right;
  Root2Left  = Root2 == NULL ? NULL : Root2->left;
  Root2Right = Root2 == NULL ? NULL : Root2->right;
  Dfs (Root1Left,  Root2Left,  &Root, true);
  Dfs (Root1Right, Root2Right, &Root, false);
}

//
// You are given two binary trees root1 and root2.
//
// Imagine that when you put one of them to cover the other, some nodes of the
// two trees are overlapped while the others are not. You need to merge the two
// trees into a new binary tree. The merge rule is that if two nodes overlap,
// then sum node values up as the new value of the merged node. Otherwise,
// the NOT null node will be used as the node of the new tree.
//
// Return the merged tree.
//
// Note: The merging process must start from the root nodes of both trees.
//
// Runtime: 28 ms
// Memory Usage: 23.7 MB
//
struct TreeNode* mergeTrees(struct TreeNode* root1, struct TreeNode* root2){
  struct TreeNode  *Root;

  Root = NULL;
  Dfs (root1, root2, &Root, true);
  return Root;
}
#endif

#if 1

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


struct TreeNode* Dfs (struct TreeNode* Root1, struct TreeNode* Root2){
  struct TreeNode *Root;


  if (Root1 == NULL &&  Root2 == NULL) {
    return NULL;
  }
  Root = newNode ((Root1 != NULL ? Root1->val : 0) + (Root2 != NULL ? Root2->val : 0));
  Root->left  = Dfs (Root1 == NULL ? NULL : Root1->left,  Root2 == NULL ? NULL : Root2->left);
  Root->right = Dfs (Root1 == NULL ? NULL : Root1->right, Root2 == NULL ? NULL : Root2->right);
  return Root;
}

//
// You are given two binary trees root1 and root2.
//
// Imagine that when you put one of them to cover the other, some nodes of the
// two trees are overlapped while the others are not. You need to merge the two
// trees into a new binary tree. The merge rule is that if two nodes overlap,
// then sum node values up as the new value of the merged node. Otherwise,
// the NOT null node will be used as the node of the new tree.
//
// Return the merged tree.
//
// Note: The merging process must start from the root nodes of both trees.
//
// Runtime: 69 ms
// Memory Usage: 24.6 MB
//
struct TreeNode* mergeTrees(struct TreeNode* root1, struct TreeNode* root2){
  struct TreeNode  *Root;

  //
  // Although we can use input node for merged tree, I think we should not change the input tree.
  // We still need allocate nodes for mereged tree to prevent from chnaing input tree nodes.
  //
  Root = Dfs (root1, root2);
  return Root;
}
#endif
//
// Example 1:
// Input: root1 = [1,3,2,5], root2 = [2,1,3,null,4,null,7]
// Output: [3,4,5,5,4,null,7]
//
// Example 2:
// Input: root1 = [1], root2 = [1,2]
// Output: [2,2]
//
void
main (
  void
  )
{
  struct TreeNode  *Root1;
  struct TreeNode  *Root2;
  struct TreeNode  *Root3;

  Root1 = newNode (1);
  Root1->left  = newNode (3);
  Root1->right = newNode (2);
  Root1->left->left  = newNode (5);
  PrintInorder (Root1);
  Root2 = newNode (2);
  Root2->left  = newNode (1);
  Root2->right = newNode (3);
  Root2->left->right  = newNode (4);
  Root2->right->right  = newNode (7);
  PrintInorder (Root2);

  Root3 = mergeTrees (Root1, Root2);
  PrintInorder (Root3);

  Root1 = newNode (1);

  Root2 = newNode (1);
  Root2->left  = newNode (2);
  Root3 = mergeTrees (Root1, Root2);
  PrintInorder (Root3);
}