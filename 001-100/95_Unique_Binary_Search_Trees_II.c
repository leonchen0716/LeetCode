#include <stdio.h>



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


void InOrder(struct TreeNode *root)
{
    if(root != NULL)
    {
        InOrder(root->left);
        printf("%d ", root->val);
        InOrder(root->right);
    }
}


void InOrderHelper(struct TreeNode *root, int* returnSize, int* Buffer)
{
  if (root == NULL) {
    return;
  }
  InOrderHelper(root->left, returnSize, Buffer);
  Buffer[(*returnSize)++] = root->val;
  InOrderHelper(root->right, returnSize, Buffer);
}

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* inorderTraversal(struct TreeNode* root, int* returnSize){
  int  *Buffer;

  *returnSize = 0;
  if (root == NULL) {
    return NULL;
  }
  Buffer = (int *)calloc (100, sizeof (int));
  InOrderHelper (root, returnSize, Buffer);
  return Buffer;
}

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}




struct TreeNode** GenerateTreesHelper(int Start, int End, int* ReturnSize){
  int                 Index;
  int                 LeftCount;
  int                 RightCount;
  int                 RIndex;
  int                 LIndex;
  struct TreeNode     **LeftChild;
  struct TreeNode     **RightChild;
  struct TreeNode     **ReturnBuffer;
  struct TreeNode     *Root;
  int                 Count;

  *ReturnSize = 0;
	if (End < Start) {
		ReturnBuffer = (struct TreeNode**)calloc(1, sizeof(struct TreeNode*));
		*ReturnSize = 1;
		return ReturnBuffer;
	}
	if (Start == End) {
		ReturnBuffer = (struct TreeNode**)malloc(sizeof(struct TreeNode*));
		ReturnBuffer[0] = (struct TreeNode*)malloc(sizeof(struct TreeNode));
		ReturnBuffer[0]->val = Start;
		ReturnBuffer[0]->left = NULL;
		ReturnBuffer[0]->right = NULL;
		*ReturnSize = 1;
		return ReturnBuffer;
	}




  ReturnBuffer = (struct TreeNode**)malloc (sizeof(struct TreeNode*));
  for (Index = Start; Index <= End; Index++) {
    LeftChild  = GenerateTreesHelper (Start, Index - 1, &LeftCount);
    RightChild = GenerateTreesHelper (Index + 1, End, &RightCount);
    ReturnBuffer = (struct TreeNode**)realloc (ReturnBuffer, (LeftCount * RightCount + (*ReturnSize)) * sizeof(struct TreeNode*));
    for (RIndex = 0; RIndex < RightCount; RIndex++) {
      for (LIndex = 0; LIndex < LeftCount; LIndex++) {
        Root = (struct TreeNode *)malloc (sizeof(struct TreeNode));
        Root->val = Index;
        Root->left = LeftChild[LIndex];
        Root->right = RightChild[RIndex];
        ReturnBuffer[(*ReturnSize)++] = Root;
      }
    }
  }

  return ReturnBuffer;
}

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
struct TreeNode** generateTrees(int n, int* returnSize){

  *returnSize = 0;
  if(n == 0) {
    return NULL;
  }
  return GenerateTreesHelper (1, n, returnSize);
}

int
main (
  void
  )
{
  int               ReturnSize;
  struct TreeNode   **ReturnBuffer;
  int               Index;

  ReturnBuffer = generateTrees (5, &ReturnSize);

  for (Index = 0; Index < ReturnSize; Index++) {
    printf ("\n");
    InOrder (ReturnBuffer[Index]);
    printf ("\n");
  }


}