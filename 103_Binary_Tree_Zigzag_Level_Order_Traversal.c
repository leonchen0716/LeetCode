#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     struct ListNode *next;
 * };
 */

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


struct TreeNode* insert(struct TreeNode* node, int val)
{

    /* 1.  Perform the normal BST insertion */
    if (node == NULL)
        return(newNode(val));

    if (val < node->val)
        node->left  = insert(node->left, val);
    else if (val > node->val)
        node->right = insert(node->right, val);
    else // Equal keys are not allowed in BST
        return node;

    return node;
}

void InOrder(struct TreeNode *root, int Deepth) {
    if(root != NULL)
    {
        InOrder(root->left, Deepth + 1);
        printf("The deepth is %d and the value is %d\n", Deepth, root->val);
        InOrder(root->right,Deepth + 1);
    }
}

void PrintInorder (struct TreeNode *root) {
  printf ("\n");
  InOrder (root, 0);
  printf ("\n");
}

#define SWAP(x, y) \
    int tmp = x;\
    x = y;\
    y = tmp;

int   BaseSize;
int   *BaseColSizes;

void LevelOrderHelper (struct TreeNode* Node, int* returnSize, int** returnColumnSizes, int ***ReturnBuffer, int Deepth){
  int  Index;
  int  NewBaseSize;

  if(Node == NULL) {
    return;
  }
  LevelOrderHelper (Node->left, returnSize, returnColumnSizes, ReturnBuffer, Deepth + 1);
  if (Deepth + 1 >=  BaseSize) {
    NewBaseSize = Deepth + 3;
    *ReturnBuffer      = (int **)realloc (*ReturnBuffer,      NewBaseSize * sizeof (int *));
    *returnColumnSizes = (int *)realloc  (*returnColumnSizes, NewBaseSize * sizeof (int));
    BaseColSizes       = (int *)realloc   (BaseColSizes,      NewBaseSize * sizeof (int));
    for (Index = BaseSize; Index < NewBaseSize; Index++) {
      (*ReturnBuffer)[Index] = (int *)calloc (NewBaseSize, sizeof (int));
      BaseColSizes[Index] = NewBaseSize;
      (*returnColumnSizes)[Index] = 0;
    }
  }
  if ((*returnColumnSizes)[Deepth] == BaseColSizes[Deepth]) {
    BaseColSizes[Deepth] *= 2;
    (*ReturnBuffer)[Deepth] = (int *)realloc ((*ReturnBuffer)[Deepth], BaseColSizes[Deepth] * sizeof (int));
  }
  (*ReturnBuffer)[Deepth][(*returnColumnSizes)[Deepth]++] = Node->val;
  if (*returnSize < Deepth + 1) {
    *returnSize = Deepth + 1;
  }
  LevelOrderHelper (Node->right, returnSize, returnColumnSizes, ReturnBuffer, Deepth + 1);
}

void RevertArray (int  *Array, int ArraySize) {
  int Right;
  int Left;

  Right = ArraySize - 1;
  Left = 0;

  while (Right > Left) {
    SWAP (Array[Left], Array[Right]);
    Left++;
    Right--;
  }

}

/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
//
// Input: root = [3,9,20,null,null,15,7]
// Output: [[3],[9,20],[15,7]]
//
int** levelOrder(struct TreeNode* root, int* returnSize, int** returnColumnSizes){
  int   **ReturnBuffer;
  int   Index;

  BaseSize     = 16;
  *returnSize = 0;
  *returnColumnSizes = NULL;
  if (root == NULL) {
    return NULL;
  }
  ReturnBuffer      = (int **)calloc (BaseSize, sizeof (int *));
  *returnColumnSizes = (int *)calloc (BaseSize, sizeof (int));
  BaseColSizes      = (int *)calloc (BaseSize, sizeof (int));
  for (Index = 0; Index < BaseSize; Index++) {
    BaseColSizes[Index] = BaseSize;
    ReturnBuffer[Index] = (int *)calloc (BaseSize, sizeof (int));
  }

  LevelOrderHelper (root, returnSize, returnColumnSizes, &ReturnBuffer, 0);
  printf ("finish level order\n");
  for (Index = 1; Index < *returnSize; Index += 2) {
    RevertArray (ReturnBuffer[Index], (*returnColumnSizes)[Index]);
  }
  free (BaseColSizes);

  return ReturnBuffer;
}

PrintDoulbePointer (int ** matrix, int matrixSize, int *returnColumnSizes) {

  int Row;
  int Col;

  printf ("The matrixSize is %d \n", matrixSize);
  for (Row = 0; Row < matrixSize; Row++) {
    printf ("(%03d). ", Row + 1);
    for (Col = 0; Col < returnColumnSizes[Row]; Col++) {
       printf ("  %3d", matrix [Row][Col]);
    }
    printf ("\n");
  }
  printf ("\n");

}

int
main (
  void
  )
{
  struct TreeNode *Node;
  struct TreeNode *Node2;
  struct TreeNode *NewNode;
  int    ReturnSize;
  int    *ReturnColSizes;
  int    **ReturnBuffer;


//  Node = NULL;
//  Node = insert (Node, 3);
//  NewNode = newNode (9);
//  Node->left = NewNode;
//  NewNode = newNode (20);
//  Node->right = NewNode;
//  NewNode = newNode (15);
//  Node->right->left = NewNode;
//  NewNode = newNode (7);
//  Node->right->right = NewNode;
////  NewNode = newNode (4);
////  Node->left->right = NewNode;
////  Node->right->right = NewNode;
//  PrintInorder (Node);
//  ReturnBuffer = levelOrder (Node, &ReturnSize, &ReturnColSizes);
//  PrintDoulbePointer (ReturnBuffer, ReturnSize, ReturnColSizes);
  Node = NULL;
  Node = insert (Node, 1);
  NewNode = newNode (2);
  Node->left = NewNode;
  NewNode = newNode (3);
  Node->left->left = NewNode;
  NewNode = newNode (4);
  Node->left->left->left = NewNode;
  NewNode = newNode (5);
  Node->left->left->left->left = NewNode;

  PrintInorder (Node);
  ReturnBuffer = levelOrder (Node, &ReturnSize, &ReturnColSizes);
  PrintDoulbePointer (ReturnBuffer, ReturnSize, ReturnColSizes);
//  printf ("Is Symmetric ? %s\n", isSymmetric (Node) ? "True" : "False");

//
//  recoverTree (Node);
//  PrintInorder (Node);
//
//  Node = NULL;
//  Node = insert (Node, 3);
//  NewNode = newNode (1);
//  Node->left = NewNode;
//  NewNode = newNode (4);
//  Node->right = NewNode;
//  NewNode = newNode (2);
//  Node->right->left = NewNode;
//
//  PrintInorder (Node);
//
//  recoverTree (Node);
//  PrintInorder (Node);
//  Node = NULL;
//  Node = insert (Node, 1);
//  NewNode = newNode (2);
//  Node->left = NewNode;
//
//  Node2 = NULL;
//  Node2 = insert (Node2, 1);
//  NewNode = newNode (2);
//  Node2->right = NewNode;
//
//  printf ("Is it true? %s\n", isSameTree (Node, Node2) ? "True" : "False");
//
//  Node = NULL;
//  Node = insert (Node, 1);
//  NewNode = newNode (2);
//  Node->left = NewNode;
//  NewNode = newNode (1);
//  Node->right = NewNode;
//
//  Node2 = NULL;
//  Node2 = insert (Node2, 1);
//  NewNode = newNode (2);
//  Node2->right = NewNode;
//  NewNode = newNode (1);
//  Node2->left = NewNode;
//
//  printf ("Is it true? %s\n", isSameTree (Node, Node2) ? "True" : "False");


}