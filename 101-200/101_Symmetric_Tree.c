#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

#define SWAP(x, y) \
    int tmp = x;\
    x = y;\
    y = tmp;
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

void InOrder(struct TreeNode *root) {
    if(root != NULL)
    {
        InOrder(root->left);
        printf("%d ", root->val);
        InOrder(root->right);
    }
}

void PrintInorder (struct TreeNode *root) {
  printf ("\n");
  InOrder (root);
  printf ("\n");
}




bool IsMirror (struct TreeNode *left, struct TreeNode *right) {

  if (left == NULL && right == NULL)  {
    return true;
  }

  if ((left == NULL && right != NULL) ||
      (left != NULL && right == NULL) ||
      left->val != right->val) {
     return false;
  }

  if (!IsMirror (left->left, right->right)) {
    return false;
  }
  if (!IsMirror (left->right, right->left)) {
    return false;
  }
  return true;
}

//
//Given the root of a binary tree, check whether it is a mirror of
//itself (i.e., symmetric around its center).
//
//Input: root = [1,2,2,3,4,4,3]
//Output: true
//
//Input: root = [1,2,2,null,3,null,3]
//Output: false
//
bool isSymmetric(struct TreeNode* root){
  if (root == NULL || (root->left == NULL && root->right == NULL)) {
    return true;
  }

  if ((root->left == NULL && root->right != NULL) ||
      (root->left != NULL && root->right == NULL)) {
    return false;
  }
  return IsMirror (root->left, root->right);
}

int
main (
  void
  )
{
  struct TreeNode *Node;
  struct TreeNode *Node2;
  struct TreeNode *NewNode;

  Node = NULL;
  Node = insert (Node, 1);
  NewNode = newNode (2);
  Node->left = NewNode;
  NewNode = newNode (2);
  Node->right = NewNode;
  NewNode = newNode (3);
  Node->left->left = NewNode;
  Node->right->right = NewNode;
//  NewNode = newNode (4);
//  Node->left->right = NewNode;
//  Node->right->right = NewNode;
  PrintInorder (Node);

  printf ("Is Symmetric ? %s\n", isSymmetric (Node) ? "True" : "False");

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