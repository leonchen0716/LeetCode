#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>



struct TreeNode {
  int val;
  struct TreeNode *left;
  struct TreeNode *right;
};

void MyPathSum (struct TreeNode* Node, int Sum,  int *Buffer, int UsedBufferItem,  int ***ReturnBuffer, int* returnSize, int** returnColumnSizes) {

  if (Node == NULL) {
    return;
  }
  if (Sum == Node->val && Node->left == NULL && Node->right == NULL) {
    *returnColumnSizes = realloc(*returnColumnSizes, sizeof(int) * (*returnSize + 1));
    (*returnColumnSizes)[*returnSize] =  UsedBufferItem + 1;
    *ReturnBuffer = realloc(*ReturnBuffer, sizeof(int *) * (*returnSize + 1));
    (*ReturnBuffer)[*returnSize] = malloc(sizeof(int) * (UsedBufferItem + 1));
    memcpy ((*ReturnBuffer)[*returnSize], Buffer, (UsedBufferItem) * sizeof (int));
    (*ReturnBuffer)[*returnSize][UsedBufferItem] = Node->val;
    (*returnSize)++;
    return;
  }
  Buffer[UsedBufferItem] = Node->val;
  MyPathSum (Node->left, Sum - Node->val, Buffer, UsedBufferItem + 1, ReturnBuffer, returnSize, returnColumnSizes);
  MyPathSum (Node->right, Sum - Node->val, Buffer, UsedBufferItem + 1, ReturnBuffer, returnSize, returnColumnSizes);

}

/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
int** pathSum(struct TreeNode* root, int targetSum, int *returnSize, int **returnColumnSizes){

  int      *Buffer;
  int      **ReturnBuffer;

  Buffer = (int *)malloc (5000 * sizeof (int));
  ReturnBuffer = NULL;
  *returnSize = 0;
  *returnColumnSizes = NULL;
  MyPathSum (root, targetSum, Buffer, 0, &ReturnBuffer, returnSize, returnColumnSizes);
  return ReturnBuffer;
}

void InOrder(struct TreeNode *root)
{
    if(root != NULL)
    {
        InOrder(root->left);
        printf("%d ", root->val);
        InOrder(root->right);
    }
}

void
main (
  void
  )
{
  struct TreeNode      Node1 = {5};
  struct TreeNode      Node2 = {4};
  struct TreeNode      Node3 = {11};
  struct TreeNode      Node4 = {7};
  struct TreeNode      Node5 = {2};
  struct TreeNode      Node6 = {8};
  struct TreeNode      Node7 = {13};
  struct TreeNode      Node8 = {4};
  struct TreeNode      Node9 = {5};
  struct TreeNode      Node10 = {1};
  struct TreeNode      *Root;
  int                  ReturnSize;
  int                  *ReturnColumnSizes;
  int                  **ReturnBuffer;
  int                  Index;
  int                  Index1;

  Root = &Node1;

  Node1.left  = &Node2;
  Node2.left  = &Node3;
  Node3.left  = &Node4;
  Node3.right = &Node5;

  Node1.right = &Node6;
  Node6.left  = &Node7;
  Node6.right = &Node8;
  Node8.left  = &Node9;
  Node8.right = &Node10;

  InOrder (Root);

  ReturnBuffer = pathSum (Root, 22, &ReturnSize, &ReturnColumnSizes);

  printf ("The ReturnSize is %d\n", ReturnSize);
  for (Index = 0; Index < ReturnSize; Index++) {
    printf ("The ReturnColumnSizes is %d\n", ReturnColumnSizes[Index]);
  }
  for (Index = 0; Index < ReturnSize; Index++) {
    for (Index1 = 0; Index1 < ReturnColumnSizes[Index]; Index1++) {
      printf ("   %d", ReturnBuffer[Index][Index1]);
    }
    printf ("\n");
  }

}