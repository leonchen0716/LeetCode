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

void preOrder(struct TreeNode *root)
{
    if(root != NULL)
    {
        printf("%d ", root->val);
        preOrder(root->left);
        preOrder(root->right);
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

void
PrintTwoDimensionalStringArray (char ***matrix, int Rows, int Cols) {

  int Row;
  int Col;

  printf ("\n");
  for (Row = 0; Row < Rows; Row++) {
    printf ("\n[");

    for (Col = 0; Col < Cols; Col++) {
      if (Col != Cols - 1) {
        printf ("%s, ", matrix[Row][Col]);
      } else {
        printf ("%s", matrix[Row][Col]);
      }
    }
    printf ("]");
  }
  printf ("\n");
}


void PrintInorder (struct TreeNode *root) {
  printf ("\n");
  InOrder2 (root, 0);
  printf ("\n");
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

void Dfs (struct TreeNode* root, char ***RetBuffer, int Row, int StartCol, int EndCol) {
   if (root == NULL) {
     return;
   }
   sprintf (RetBuffer[Row][(EndCol + StartCol) / 2], "%d", root->val);
   Dfs (root->left, RetBuffer, Row + 1, StartCol, (EndCol + StartCol) / 2 - 1 );
   Dfs (root->right, RetBuffer, Row + 1, (EndCol + StartCol) / 2 + 1, EndCol);
}

//
// Given the root of a binary tree, construct a 0-indexed m x n string matrix res
// that represents a formatted layout of the tree. The formatted layout matrix should
// be constructed using the following rules:
//
// The height of the tree is height and the number of rows m should be equal to height + 1.
// The number of columns n should be equal to 2height+1 - 1.
// Place the root node in the middle of the top row (more formally, at location res[0][(n-1)/2]).
// For each node that has been placed in the matrix at position res[r][c], place its left child at
// res[r+1][c-2height-r-1] and its right child at res[r+1][c+2height-r-1].
// Continue this process until all the nodes in the tree have been placed.
// Any empty cells should contain the empty string "".
// Return the constructed matrix res.
//
// Runtime: 8 ms
// Memory Usage: 6.8 MB
//
char *** printTree(struct TreeNode* root, int* returnSize, int** returnColumnSizes) {
  int  TreeHeight;
  char ***RetBuffer;
  int  Row;
  int  Col;
  int  Cols;

  TreeHeight = GetHeight (root);
  *returnSize = TreeHeight;
  Cols = (int)pow (2, TreeHeight) - 1;
  *returnColumnSizes = malloc (TreeHeight * sizeof (int));
  RetBuffer = malloc (TreeHeight * sizeof (char **));
  for (Row = 0; Row < TreeHeight; Row ++) {
    RetBuffer[Row] = malloc (Cols * sizeof (char *));
    (*returnColumnSizes)[Row] = Cols;
    for (Col = 0; Col < Cols; Col++) {
      RetBuffer[Row][Col] = calloc (4, sizeof (char));
    }
  }
  Dfs (root, RetBuffer, 0, 0, Cols);

  return RetBuffer;
}


//
//Example 1:
//
//
//Input: root = [1,2]
//Output:
//[["","1",""],
// ["2","",""]]
//Example 2:
//
//
//Input: root = [1,2,3,null,4]
//Output:
//[["","","","1","","",""],
// ["","2","","","","3",""],
// ["","","4","","","",""]]
//
void
main (
  void
  )
{
  struct TreeNode    *Root;
  int  RetSize;
  int  *RetCol;
  char ***RetBuffer;

  Root       = newNode (1);
  Root->left = newNode (2);

//  printf ("Heigh is %d\n", GetHeight (Root));

  RetBuffer = printTree (Root, &RetSize, &RetCol);

  PrintTwoDimensionalStringArray (RetBuffer, RetSize, RetCol[0]);
  Root       = newNode (1);
  Root->left = newNode (2);
  Root->right = newNode (3);
  Root->left->right = newNode (4);
  Root->left->right->right = newNode (5);

//  printf ("Heigh is %d\n", GetHeight (Root));
  RetBuffer = printTree (Root, &RetSize, &RetCol);

  PrintTwoDimensionalStringArray (RetBuffer, RetSize, RetCol[0]);
//  printf ("POW (2,5) is %d\n", (int)pow (2, 5));
}


