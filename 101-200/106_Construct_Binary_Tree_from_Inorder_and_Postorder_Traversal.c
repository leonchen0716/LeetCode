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

//
// build tree by using inorder and postorder arrays.
//
struct TreeNode* buildTree(int* inorder, int inorderSize, int* postorder, int postorderSize) {
  int             LeftSize;
  int             RightSize;
  struct TreeNode *Root;

  if (postorderSize == 0) {
    return NULL;
  }

  Root= malloc(sizeof(struct TreeNode));
  Root->val = postorder[postorderSize - 1];

  /*
   * We know root exists in our inorder array, so we can find the size of the left subtree by searching for it
   */
  LeftSize = 0;
  while (inorder[LeftSize] != Root->val) {
    LeftSize++;
  }
  RightSize = postorderSize - LeftSize - 1;

  /*
   * So we can find our left subtree:
   *      (preorder[0], preorder[left_size]]
   *      [inorder[0], inorder[left_size])
   * and our right subtree:
   *      (preorder[left_size], preorder[preorder_size])
   *      (inorder[left_size], inorder[inorder_size])
   */
  Root->left = buildTree(inorder, LeftSize, postorder, LeftSize);
  Root->right = buildTree(inorder + LeftSize + 1, RightSize, postorder + LeftSize, RightSize);

  return Root;
}

int
main (
  void
  )
{
  struct TreeNode *Node;
  int InOrder[5] = {9,3,15,20,7};
  int PostOrder[5] = {9,15,7,20,3};

  Node = buildTree (InOrder, sizeof (InOrder) / sizeof (InOrder[0]), PostOrder, sizeof (PostOrder) / sizeof (PostOrder[0]));
  PrintInorder (Node);
}