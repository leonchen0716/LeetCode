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

struct TreeNode* newNode(int val)
{
    struct TreeNode* node = (struct TreeNode*)
                        malloc(sizeof(struct TreeNode));
    node->val   = val;
    node->left   = NULL;
    node->right  = NULL;
    return(node);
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


int FindtiltHelp (struct TreeNode* root, int *Result) {
  int  Left;
  int  Right;
  int  Tile;

  if (root == NULL) {
    return 0;
  }

  Left  =  FindtiltHelp (root->left, Result);
  Right =  FindtiltHelp (root->right, Result);
  Tile = Left - Right > 0 ? Left - Right : Right - Left;
  *Result += Tile;
  return Left + Right + root->val;
}

//
// Given the root of a binary tree, return the sum of every tree node's tilt.
//
// The tilt of a tree node is the absolute difference between the sum of all left subtree
// node values and all right subtree node values. If a node does not have a left child,
// then the sum of the left subtree node values is treated as 0. The rule is similar if
// the node does not have a right child.
//
// Runtime: 26 ms
// Memory Usage: 10.2 MB
//
int findTilt(struct TreeNode* root){
  int  Result;

  Result = 0;
  FindtiltHelp (root, &Result);
  return Result;
}

//int Result;
//
//int FindtiltHelp (struct TreeNode* root) {
//  int  Left;
//  int  Right;
//  int  Tile;
//
//  if (root == NULL) {
//    return 0;
//  }
//
//  Left  =  FindtiltHelp (root->left);
//  Right =  FindtiltHelp (root->right);
//  Tile = Left - Right > 0 ? Left - Right : Right - Left;
//  Result += Tile;
//  return Left + Right + root->val;
//}
//
////
//// Given the root of a binary tree, return the sum of every tree node's tilt.
////
//// The tilt of a tree node is the absolute difference between the sum of all left subtree
//// node values and all right subtree node values. If a node does not have a left child,
//// then the sum of the left subtree node values is treated as 0. The rule is similar if
//// the node does not have a right child.
////
//// Runtime: 26 ms
//// Memory Usage: 10.2 MB
////
//int findTilt(struct TreeNode* root){
//
//  Result = 0;
//  FindtiltHelp (root);
//  return Result;
//}

//
// Example 1:
//
//
// Input: root = [1,2,3]
// Output: 1
// Explanation:
// Tilt of node 2 : |0-0| = 0 (no children)
// Tilt of node 3 : |0-0| = 0 (no children)
// Tilt of node 1 : |2-3| = 1 (left subtree is just left child, so sum is 2; right subtree is just right child, so sum is 3)
// Sum of every tilt : 0 + 0 + 1 = 1
// Example 2:
//
//
// Input: root = [4,2,9,3,5,null,7]
// Output: 15
// Explanation:
// Tilt of node 3 : |0-0| = 0 (no children)
// Tilt of node 5 : |0-0| = 0 (no children)
// Tilt of node 7 : |0-0| = 0 (no children)
// Tilt of node 2 : |3-5| = 2 (left subtree is just left child, so sum is 3; right subtree is just right child, so sum is 5)
// Tilt of node 9 : |0-7| = 7 (no left child, so sum is 0; right subtree is just right child, so sum is 7)
// Tilt of node 4 : |(3+5+2)-(9+7)| = |10-16| = 6 (left subtree values are 3, 5, and 2, which sums to 10; right subtree values are 9 and 7, which sums to 16)
// Sum of every tilt : 0 + 0 + 0 + 2 + 7 + 6 = 15
// Example 3:
//
//
// Input: root = [21,7,14,1,1,2,2,3,3]
// Output: 9
//
void
main (
  void
  )
{
  struct TreeNode  *Root;

  Root = newNode (1);
  Root->left = newNode (2);
  Root->right = newNode (3);

  printf ("findTilt is %d\n", findTilt (Root));

  Root = newNode (4);
  Root->left  = newNode (2);
  Root->right = newNode (9);
  Root->left->left   = newNode (3);
  Root->left->right  = newNode (5);
  Root->right->right = newNode (7);
  printf ("findTilt is %d\n", findTilt (Root));

  Root = newNode (21);
  Root->left  = newNode (7);
  Root->right = newNode (14);
  Root->left->left   = newNode (1);
  Root->left->right  = newNode (1);
  Root->right->left  = newNode (2);
  Root->right->right = newNode (2);
  Root->left->left->left   = newNode (3);
  Root->left->left->right  = newNode (3);

  printf ("findTilt is %d\n", findTilt (Root));

}