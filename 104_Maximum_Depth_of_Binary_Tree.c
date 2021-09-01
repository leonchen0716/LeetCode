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

/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     struct TreeNode *left;
 *     struct TreeNode *right;
 * };
 */
void maxDepthHelper (struct TreeNode* root, int *MaximumDepth, int Deepth){

  if (root == NULL) {
    return;
  }
  maxDepthHelper (root->left, MaximumDepth, Deepth + 1);
  if (*MaximumDepth < Deepth + 1) {
    *MaximumDepth = Deepth + 1;
  }
  maxDepthHelper (root->right, MaximumDepth, Deepth + 1);
}

int maxDepth(struct TreeNode* root){
  int   MaximumDepth;
  if (root == NULL) {
    return 0;
  }
  MaximumDepth = 0;
  maxDepthHelper (root, &MaximumDepth, 0);
  return MaximumDepth;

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
////  NewNode = newNode (4);
////  Node->left->right = NewNode;
////  Node->right->right = NewNode;
  PrintInorder (Node);
  printf ("The Deepth is %d\n", maxDepth (Node));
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
  printf ("The Deepth is %d\n", maxDepth (Node));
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