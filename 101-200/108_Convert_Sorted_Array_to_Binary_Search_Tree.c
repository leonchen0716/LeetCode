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
// Given an integer array nums where the elements are sorted in ascending order, convert it to a
// height-balanced binary search tree.
//
// A height-balanced binary tree is a binary tree in which the depth of the two subtrees of every
// node never differs by more than one.
//
// Input: nums = [-10,-3,0,5,9]
// Output: [0,-3,9,-10,null,5]
// Explanation: [0,-10,5,null,-3,null,9] is also accepted:
//
struct TreeNode* sortedArrayToBST(int* nums, int numsSize) {
  int       Mid;
  struct    TreeNode  *Node;

  if (numsSize <= 0 || nums == NULL) {
    return NULL;
  }
  Mid = numsSize / 2;
  Node = (struct TreeNode*) malloc(sizeof(struct TreeNode));
  Node->val = nums[Mid];
  Node->left = sortedArrayToBST (nums, Mid);
  Node->right = sortedArrayToBST (nums + Mid + 1, numsSize - Mid - 1);
  return Node;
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

//Input: preorder = [3,9,20,15,7], inorder = [9,3,15,20,7]
//Output: [3,9,20,null,null,15,7]

  int PreOrder[5] = {3,9,20,15,7};
  int PreOrder2[5] = {-10,-3,0,5,9};
//  int InOrder[5] = {9,3,15,20,7};
//  int InOrder[2] = {1,2};
//  int PreOrder[2] = {2,1};


  Node = sortedArrayToBST (PreOrder, sizeof (PreOrder) / sizeof (PreOrder[0]));
  PrintInorder (Node);

  Node = sortedArrayToBST (PreOrder2, sizeof (PreOrder2) / sizeof (PreOrder2[0]));
  PrintInorder (Node);

}