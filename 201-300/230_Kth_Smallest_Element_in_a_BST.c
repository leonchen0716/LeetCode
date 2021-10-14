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
    struct TreeNode* node = (struct TreeNode*)
                        malloc(sizeof(struct TreeNode));
    node->val   = val;
    node->left   = NULL;
    node->right  = NULL;
    return(node);
}

int Ans;
bool Found;
void kthSmallestHelper(struct TreeNode* root, int k, int *Index){

  if (root == NULL) {
    return;
  }
  kthSmallestHelper (root->left, k, Index);
  if (*Index == k && !Found) {
    Ans = root->val;
    Found = true;
    return;
  }
  (*Index)++;
  kthSmallestHelper (root->right, k, Index);
}

//
// Given the root of a binary search tree, and an integer k, return the kth smallest
// value (1-indexed) of all the values of the nodes in the tree.
//
// Input: root = [3,1,4,null,2], k = 1
// Output: 1
//
// Input: root = [5,3,6,2,4,null,null,1], k = 3
// Output: 3
//
// Runtime: 8 ms
// Memory Usage: 10.4 MB
//
int kthSmallest(struct TreeNode* root, int k){
  int   Index;

  Index = 1;
  Found = false;
  //
  // Using inorder troaversal and return as early as possible.
  //
  kthSmallestHelper (root, k, &Index);

  return Ans;
}

int
main (
  void
  )
{
  struct TreeNode   *Head;

  Head =  newNode (3);
  Head->left = newNode (1);
  Head->right = newNode (4);
  Head->left->right = newNode (2);

  printf ("The kthSmallest is %d\n", kthSmallest (Head, 1));

//Input: root = [5,3,6,2,4,null,null,1], k = 3
//Output: 3

  Head =  newNode (5);
  Head->left = newNode (3);
  Head->right = newNode (6);
  Head->left->left = newNode (2);
  Head->left->right = newNode (4);
  Head->left->left->left = newNode (1);

  printf ("The kthSmallest is %d\n", kthSmallest (Head, 3));

}

