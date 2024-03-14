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

#if 0
bool IsValidBSTHelper(struct TreeNode *Node, long long  Min, long long Max)
{
    if (Node == NULL) {
      return true;
    }
    if (Node->val <= Min || Node->val >= Max) {
      return false;
    }

    if (!IsValidBSTHelper(Node->left, Min, Node->val)) {
      return false;
    }
    if (!IsValidBSTHelper(Node->right, Node->val, Max)) {
      return false;
    }
    return true;
}
//
// Given the root of a binary tree, determine if it is a valid binary search tree (BST).
//
// A valid BST is defined as follows:
//
// The left subtree of a node contains only nodes with keys less than the node's key.
// The right subtree of a node contains only nodes with keys greater than the node's key.
// Both the left and right subtrees must also be binary search trees.
//

//
// I don't understand the BST definition so I need check it again.
//
bool isValidBST(struct TreeNode* root){

  return IsValidBSTHelper (root, INT_MIN - 1, INT_MAX + 1);


//  if (root == NULL) {
//    return true;
//  }
//   //     - 5--
//   //    4   -- 6
//   //          /  \
//   //         3    7
//   //
//   // 3 is smaller than 5 so it should be false.
//   //
//
//  if ((root->left != NULL && root->left->val >= root->val) ||
//      (root->right != NULL && root->right->val <= root->val)) {
//    return false;
//  }
//  if (!isValidBST(root->left)) {
//    return false;
//  }
//  if (!isValidBST(root->right)) {
//    return false;
//  }
//  return true;
}
#endif


bool IsValidBSTHelper(struct TreeNode *Node, struct TreeNode *MinNode, struct TreeNode *MaxNode)
{
    if (Node == NULL) {
      return true;
    }
    if ((MinNode != NULL && Node->val <= MinNode->val) ||
        (MaxNode != NULL && Node->val >= MaxNode->val)) {
      return false;
    }

    if (!IsValidBSTHelper(Node->left, MinNode, Node)) {
      return false;
    }
    if (!IsValidBSTHelper(Node->right, Node, MaxNode)) {
      return false;
    }
    return true;
}
//
// Given the root of a binary tree, determine if it is a valid binary search tree (BST).
//
// A valid BST is defined as follows:
//
// The left subtree of a node contains only nodes with keys less than the node's key.
// The right subtree of a node contains only nodes with keys greater than the node's key.
// Both the left and right subtrees must also be binary search trees.
//
// Runtime 3ms
// Beats 89.45% of users with C
// Memory 8.78 MB
// Beats 37.82% of users with C
//
bool isValidBST(struct TreeNode* root){
  //
  // Using NULL to prevent from using long long for INT_MAX and INT_MIN
  //
  return IsValidBSTHelper (root, NULL, NULL);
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

//  Node = insert (Node, 1);
//  Node = insert (Node, 2);
//  NewNode = newNode (3);
//  Node->right->left = NewNode;
    Node = insert (Node, 5);
    Node = insert (Node, 1);
    NewNode = newNode (4);
    Node->right = NewNode;
    insert (NewNode, 3);
    insert (NewNode, 6);

    InOrder (Node);


  printf ("Is it true? %s\n", isValidBST (Node) ? "True" : "False");
  Node = NULL;
  Node = insert (Node, 2147483647);

  printf ("Is it true? %s\n", isValidBST (Node) ? "True" : "False");

}