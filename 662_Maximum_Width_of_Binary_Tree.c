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


PrintTwoDimensionalArray (int ** matrix, int matrixSize, int matrixColSize) {

  int Row;
  int Col;

  printf ("\n");
  for (Row = 0; Row < matrixSize; Row++) {
    for (Col = 0; Col < matrixColSize; Col++) {
       printf ("  %3d", matrix [Row][Col]);
    }
    printf ("\n");
  }
  printf ("\n");

}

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


int GetHeight (struct TreeNode* Root) {
  int Left;
  int Right;

  if (Root == NULL) {
    return 0;
  }
  Left = GetHeight (Root->left);
  Right = GetHeight (Root->right);

  return Left > Right ? Left + 1 : Right + 1;
}

void Dfs (struct TreeNode* root, unsigned long long  **Buffer, int Row, unsigned long long Col) {

  if (root == NULL) {
    return;
  }
  if (Buffer[Row][0] == -1) {
    Buffer[Row][0] = Col;
  }
  Buffer[Row][1] = Col;

  Dfs (root->left, Buffer, Row + 1, 2 * Col );
  Dfs (root->right, Buffer, Row + 1, 2 * Col + 1);
}
//
// Given the root of a binary tree, return the maximum width of the given tree.
//
// The maximum width of a tree is the maximum width among all levels.
//
// The width of one level is defined as the length between the end-nodes (the leftmost
// and rightmost non-null nodes), where the null nodes between the end-nodes are also counted into the length calculation.
//
// It is guaranteed that the answer will in the range of 32-bit signed integer.
//
// Runtime: 5 ms
// Memory Usage: 8.4 MB
//
int widthOfBinaryTree(struct TreeNode* root){
  int                         TreeHeight;
  int                         Row;
  unsigned long long          **Buffer;
  unsigned long long          MaxWidth;

  //
  // Unable to remove overflow issue.
  // 1. int will cause overflow.
  // 2. long long will also cause overflow.
  // 3. Double will cause the value isn't correct.
  // 4. Using unsigned long long can resolve this issue.
  //
  TreeHeight = GetHeight (root);
  Buffer = malloc (TreeHeight * sizeof (unsigned long long  *));
  for (Row = 0; Row < TreeHeight; Row ++) {
    Buffer[Row] = calloc (2, sizeof (unsigned long long));
    Buffer[Row][0] = -1;
  }
  Dfs (root, Buffer, 0, 0);
  MaxWidth = 0;
  for (Row = 0; Row < TreeHeight; Row ++) {
    if (MaxWidth < Buffer[Row][1] - Buffer[Row][0]) {
      MaxWidth = Buffer[Row][1] - Buffer[Row][0];
    }
  }

  for (Row = 0; Row < TreeHeight; Row ++) {
    free (Buffer[Row]);
  }
  free (Buffer);

  return (int)MaxWidth + 1;
}

//
// Example 1:
//
//
// Input: root = [1,3,2,5,3,null,9]
// Output: 4
// Explanation: The maximum width existing in the third level with the length 4 (5,3,null,9).
// Example 2:
//
//
// Input: root = [1,3,null,5,3]
// Output: 2
// Explanation: The maximum width existing in the third level with the length 2 (5,3).
// Example 3:
//
//
// Input: root = [1,3,2,5]
// Output: 2
// Explanation: The maximum width existing in the second level with the length 2 (3,2).
//
void
main (
  void
  )
{
  struct TreeNode    *Root;
  int    Nums;
  Root       = newNode (1);
  Root->left = newNode (3);
  Root->right = newNode (2);
  Root->left->left = newNode (5);
  Root->left->right = newNode (3);
  Root->right->right = newNode (9);

  printf ("widthOfBinaryTree is %d \n", widthOfBinaryTree (Root));

  Root       = newNode (1);
  Root->left = newNode (3);
  Root->left->left = newNode (5);
  Root->left->right = newNode (3);
  printf ("widthOfBinaryTree is %d \n", widthOfBinaryTree (Root));
  Root       = newNode (1);
  Root->left = newNode (3);
  Root->right = newNode (2);
  Root->left->left = newNode (5);
  printf ("widthOfBinaryTree is %d \n", widthOfBinaryTree (Root));
//  Nums = -2147483648;
//  printf ("Nums is %d\n", Nums);
//  Nums += INT_MAX;
//  printf ("Nums is %d\n", Nums);
//  printf ("Nums is %d\n", -(Nums - 1));

}


