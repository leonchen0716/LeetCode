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


void PostOrder(struct TreeNode *root)
{
    if(root != NULL)
    {
        PostOrder(root->left);
        PostOrder(root->right);
        printf("%d ", root->val);
    }
}


void PostorderHelper (struct TreeNode *root, int* returnSize, int* Buffer)
{
  if (root == NULL) {
    return;
  }
  PostorderHelper(root->left, returnSize, Buffer);
  PostorderHelper(root->right, returnSize, Buffer);
  Buffer[(*returnSize)++] = root->val;
}

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* postorderTraversal(struct TreeNode* root, int* returnSize){
  int  *Buffer;

  *returnSize = 0;
  if (root == NULL) {
    return NULL;
  }
  Buffer = (int *)calloc (100, sizeof (int));
  PostorderHelper (root, returnSize, Buffer);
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

int
main (
  void
  )
{
  struct TreeNode *Node;
  struct TreeNode *NewNode;
  int    ReturnSize;
  int    *Buffer;

  Node = NULL;

  Node = insert (Node, 1);
  Node = insert (Node, 2);
  NewNode = newNode (3);
  Node->right->left = NewNode;
//  InOrder (Node);

  Buffer = postorderTraversal (Node, &ReturnSize);
//  printf ("The ReturnSize is %d\n", ReturnSize);
  PrintArray (Buffer, ReturnSize);
}