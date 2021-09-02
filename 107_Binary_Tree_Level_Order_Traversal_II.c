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

int   *BaseColSizes;
int   MaxDeepth;

void LevelOrderHelper (struct TreeNode* Node, int* returnSize, int** returnColumnSizes, int ***ReturnBuffer, int Deepth){
  int  Index;

  if(Node == NULL) {
    return;
  }
  LevelOrderHelper (Node->left, returnSize, returnColumnSizes, ReturnBuffer, Deepth + 1);

  Index = MaxDeepth - Deepth - 1;
  if ((*returnColumnSizes)[Index] == BaseColSizes[Index]) {
//    printf ("Enter Reallocate phase -- increase from %d to %d\n", BaseColSizes[Index], BaseColSizes[Index] * 2);
    BaseColSizes[Index] *= 2;
    (*ReturnBuffer)[Index] = (int *)realloc ((*ReturnBuffer)[Index], BaseColSizes[Index] * sizeof (int));
  }
  (*ReturnBuffer)[Index][(*returnColumnSizes)[Index]++] = Node->val;
  LevelOrderHelper (Node->right, returnSize, returnColumnSizes, ReturnBuffer, Deepth + 1);
}


int GetMaxDeepth (struct TreeNode* Node) {
  int  LDeepth;
  int  RDeepth;

  if (Node == NULL) {
    return 0;
  }
  LDeepth = GetMaxDeepth (Node->left) + 1;
  RDeepth = GetMaxDeepth (Node->right) + 1;

  return LDeepth > RDeepth ? LDeepth : RDeepth;
}


/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
//
// Input: root = [3,9,20,null,null,15,7]
// Output: [[15,7],[9,20],[3]]
//
int** levelOrderBottom(struct TreeNode* root, int* returnSize, int** returnColumnSizes){
  int   **ReturnBuffer;
  int   Index;

  *returnSize = 0;
  *returnColumnSizes = NULL;
  if (root == NULL) {
    return NULL;
  }
  MaxDeepth= GetMaxDeepth (root);
//  printf ("The MaxDeepth is %d\n", MaxDeepth);
  *returnSize = MaxDeepth;

  ReturnBuffer      = (int **)calloc (*returnSize, sizeof (int *));
  *returnColumnSizes = (int *)calloc (*returnSize, sizeof (int));
  BaseColSizes      = (int *)calloc (*returnSize, sizeof (int));
  for (Index = 0; Index < *returnSize; Index++) {
    BaseColSizes[Index] = *returnSize - Index;
    ReturnBuffer[Index] = (int *)calloc (*returnSize - Index, sizeof (int));
  }

  LevelOrderHelper (root, returnSize, returnColumnSizes, &ReturnBuffer, 0);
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

  Node = NULL;
  Node = insert (Node, 3);
  NewNode = newNode (9);
  Node->left = NewNode;
  NewNode = newNode (20);
  Node->right = NewNode;
  NewNode = newNode (15);
  Node->right->left = NewNode;
  NewNode = newNode (7);
  Node->right->right = NewNode;
//  PrintInorder (Node);
  ReturnBuffer = levelOrderBottom (Node, &ReturnSize, &ReturnColSizes);
  PrintDoulbePointer (ReturnBuffer, ReturnSize, ReturnColSizes);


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

//  PrintInorder (Node);
  ReturnBuffer = levelOrderBottom (Node, &ReturnSize, &ReturnColSizes);
  PrintDoulbePointer (ReturnBuffer, ReturnSize, ReturnColSizes);

  return 0;
}