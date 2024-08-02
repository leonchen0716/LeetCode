#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

void InOrder(struct TreeNode *root)
{
    if(root != NULL)
    {
        InOrder(root->left);
        printf("%d ", root->val);
        InOrder(root->right);
    }
}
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
// Given the root of a binary tree, invert the tree, and return its root.
//
// Input: root = [4,2,7,1,3,6,9]
// Output: [4,7,2,9,6,3,1]
//
// Input: root = [2,1,3]
// Output: [2,3,1]
//
// Runtime: 0 ms
// Memory Usage: 6 MB
//
struct TreeNode* invertTree(struct TreeNode* root){

  struct TreeNode  *Temp;
  if (root == NULL) {
    return NULL;
  }
  invertTree (root->left);
  invertTree (root->right);

  Temp = root->left;
  root->left = root->right;
  root->right = Temp;
  return root;
}
#endif
//
// Given the root of a binary tree, invert the tree, and return its root.
//
// Input: root = [4,2,7,1,3,6,9]
// Output: [4,7,2,9,6,3,1]
//
// Input: root = [2,1,3]
// Output: [2,3,1]
//
// Runtime: 0 ms
// Memory Usage: 6 MB
//
struct TreeNode* invertTree(struct TreeNode* root){
  //
  // Example           1                      1                      1                            1
  //                /     \                /     \                /     \                      /     \
  //               2       3      ----->  2       3     ---->    2       3       ---->        3       2
  //                 \    /  \           /       /  \           /       /  \                 /  \    /
  //                  6  5              6        5             6            5                    5  6
  struct TreeNode   *Left;
  struct TreeNode   *Right;
  if (root == NULL) {
    return NULL;
  }
  Left  = invertTree (root->left);
  Right = invertTree (root->right);

  root->left  = Right;
  root->right = Left;
  return root;
}


int
main (
  void
  )
{
   struct TreeNode    *Head;

   Head = newNode (4);
   Head->left  = newNode (2);
   Head->right =  newNode (7);
   Head->left->left   = newNode (1);
   Head->left->right  = newNode (3);
   Head->right->left  =  newNode (6);
   Head->right->right =  newNode (9);
   PrintInorder (Head);
   Head = invertTree (Head);
   PrintInorder (Head);
   Head = newNode (2);
   Head->left  = newNode (1);
//   Head->right =  newNode (3);
   PrintInorder (Head);
   Head = invertTree (Head);
   PrintInorder (Head);

   invertTree (NULL);
}



