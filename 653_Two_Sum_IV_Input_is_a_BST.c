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

#if 0
bool SearchValue (struct TreeNode* Root, struct TreeNode* Cur, int Value) {

  while (Root != NULL) {
    if (Root->val == Value && Root != Cur) {
      return true;
    }
    if (Root->val < Value) {
      Root = Root->right;
    } else {
      Root = Root->left;
    }
  }
  return false;
}

bool Dfs (struct TreeNode* Root, struct TreeNode* Cur, int Value) {
  if (Cur == NULL) {
    return false;
  }
  return Dfs (Root, Cur->left, Value) || Dfs (Root, Cur->right, Value) || SearchValue (Root, Cur, Value - Cur->val);
}

//
// Given the root of a Binary Search Tree and a target number k, return true if there exist two elements
// in the BST such that their sum is equal to the given target.
//
// Runtime: 24 ms
// Memory Usage: 15.3 MB
//
bool findTarget(struct TreeNode* root, int k){
  //
  // The straight foward idea is using DFS + binary search to find the
  // result....
  // Check other solution from Leetcode. Seems store all value in array and
  // using two pointer method is better. Therefore, rewrite two pointer method..
  //
  return Dfs (root, root, k);

}
#endif

int mValue[10000];
int mUsedSize;

void InOrderGetValue (struct TreeNode* Cur) {
  if (Cur == NULL) {
    return;
  }
  InOrderGetValue (Cur->left);
  mValue[mUsedSize++] = Cur->val;
  InOrderGetValue (Cur->right);
}
//
// Given the root of a Binary Search Tree and a target number k, return true if there exist two elements
// in the BST such that their sum is equal to the given target.
//
// Runtime: 30 ms
// Memory Usage: 14.8 MB
//
bool findTarget(struct TreeNode* root, int k){
  //
  // The straight foward idea is using DFS + binary search to find the
  // result....
  // Check other solution from Leetcode. Seems store all value in array and
  // using two pointer method is better. Therefore, rewrite two pointer method..
  //
  int Right;
  int Left;

  mUsedSize = 0;
  InOrderGetValue  (root);
  Left = 0;
  Right = mUsedSize - 1;

  while (Left < Right) {
    if (mValue[Left] + mValue[Right] == k) {
      return true;
    }
    if (mValue[Left] + mValue[Right] < k) {
      Left++;
    } else {
      Right--;
    }
  }
  return false;
}
//
// Example 1:
//
// Input: root = [5,3,6,2,4,null,7], k = 9
// Output: true
//
// Example 2:
// Input: root = [5,3,6,2,4,null,7], k = 28
// Output: false
//
void
main (
  void
  )
{
  struct TreeNode   *Root;


  Root = newNode (5);
  Root->left  = newNode (3);
  Root->right = newNode (6);
  Root->left->left  = newNode (2);
  Root->left->right  = newNode (4);
  Root->right->right = newNode (7);

  printf ("Find target ? %s\n", findTarget (Root, 9) ? "True" : "False") ;
  printf ("Find target ? %s\n", findTarget (Root, 28) ? "True" : "False") ;

  Root = newNode (1);
  printf ("Find target ? %s\n", findTarget (Root, 2) ? "True" : "False") ;

}

