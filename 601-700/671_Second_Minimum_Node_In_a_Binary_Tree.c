#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <limits.h>
#include "uthash.h"

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}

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

void TreeToArray (struct TreeNode* root, int* Record, int *Count) {
  if (root == NULL) {
    return;
  }
  Record[(*Count)++] = root->val;
  TreeToArray (root->left, Record, Count);
  TreeToArray (root->right, Record, Count);
}

int cmp(const void *a, const void *b)
{
 return *(int *)a - *(int *)b;
}

//
// Given a non-empty special binary tree consisting of nodes with
// the non-negative value, where each node in this tree has exactly
// two or zero sub-node. If the node has two sub-nodes, then this node's
// value is the smaller value among its two sub-nodes. More formally, the
// property root.val = min(root.left.val, root.right.val) always holds.
//
// Given such a binary tree, you need to output the second minimum value in
// the set made of all the nodes' value in the whole tree.
//
// If no such second minimum value exists, output -1 instead.
//
// Runtime: 0 ms
// Memory Usage: 5.8 MB
//
int findSecondMinimumValue(struct TreeNode* root) {
  int  Nodes[25];
  int  UsedCount;
  int  Index;
  int  Min;

  UsedCount = 0;
  TreeToArray (root, Nodes, &UsedCount);
  qsort(Nodes, UsedCount, sizeof(int), cmp);
  Min = Nodes[0];
  for (Index = 1; Index < UsedCount; Index++) {
    if (Nodes[Index] > Min) {
      return Nodes[Index];
    }
  }
  return -1;

}

//
// Example 1:
// Input: root = [2,2,5,null,null,5,7]
// Output: 5
// Explanation: The smallest value is 2, the second smallest value is 5.
//
//
// Example 2:
// Input: root = [2,2,2]
// Output: -1
// Explanation: The smallest value is 2, but there isn't any second smallest value.
//
void
main (
  void
  )
{
  struct TreeNode* root;

  root = newNode (2);
  root->left = newNode (2);
  root->right = newNode (5);
  root->right->left = newNode (5);
  root->right->right = newNode (7);

  printf ("The vlaue is %d\n", findSecondMinimumValue (root));

  root = newNode (2);
  root->left = newNode (2);
  root->right = newNode (2);
  printf ("The vlaue is %d\n", findSecondMinimumValue (root));
}


