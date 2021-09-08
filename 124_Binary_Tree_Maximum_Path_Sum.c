#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};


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

#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))

int MaxPathSumHelper(struct TreeNode* Node, int *MaxValue){
  int   Left;
  int   Right;
  int   MaxSingle;
  int   MaxAll;

  if (Node == NULL) {
    return 0;
  }

  Left = MaxPathSumHelper (Node->left, MaxValue);
  Right = MaxPathSumHelper (Node->right, MaxValue);

  Left  = MAX (Left , 0);
  Right = MAX (Right , 0);
  MaxSingle = MAX (Left , Right) + Node->val;
  MaxAll = Left + Right + Node->val;
  *MaxValue = MAX (*MaxValue, MaxAll);

  return MaxSingle;
}

/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     struct TreeNode *left;
 *     struct TreeNode *right;
 * };
 */
//
// A path in a binary tree is a sequence of nodes where each pair of adjacent nodes in the sequence
// has an edge connecting them. A node can only appear in the sequence at most once. Note that the
// path does not need to pass through the root.
//
// The path sum of a path is the sum of the node's values in the path.
//
// Given the root of a binary tree, return the maximum path sum of any path.
//
// Input: root = [1,2,3]
// Output: 6
// Explanation: The optimal path is 2 -> 1 -> 3 with a path sum of 2 + 1 + 3 = 6.
//
// Input: root = [-10,9,20,null,null,15,7]
// Output: 42
// Explanation: The optimal path is 15 -> 20 -> 7 with a path sum of 15 + 20 + 7 = 42.
//
int maxPathSum(struct TreeNode* root){

  int MaxValue;

  //
  // Path: 1. a Node ony can appear in the sequence at most once.
  //       2. Not need pass to root.
  //
  // Four cases: 1. Node.
  //            2. left tree + node
  //            3. right tree + node.
  //            4. left tree + right tree + node.
  // Note: the case 4 ONLY can be appear in current node. in the parent tree, we only
  ///      can use case 1, 2 and 3. Therefore, we should return the max value of case 1
  //       2, 3 to parent tree.
  //
  //
  MaxValue = INT_MIN;
  MaxPathSumHelper (root, &MaxValue);

  return MaxValue;

}

int
main (
  void
  )
{
  struct TreeNode *Head;
  struct TreeNode *NewNode;



//Input: root = [3,9,20,null,null,15,7]
//Output: true
//
//Input: root = [1,2,2,3,3,null,null,4,4]
//Output: false


  Head = newNode (1);
  NewNode = newNode (2);
  Head->left = NewNode;
  NewNode = newNode (3);
  Head->right = NewNode;
//  NewNode = newNode (3);
//  Head->left->left = NewNode;
//  NewNode = newNode (4);
//  Head->left->right = NewNode;
//  NewNode = newNode (6);
//  Head->right->right = NewNode;
//
  PrintInorder (Head);
  printf ("The max path sume is %d\n", maxPathSum (Head));
  PrintInorder (Head);

  Head = newNode (-10);
  NewNode = newNode (9);
  Head->left = NewNode;
  NewNode = newNode (20);
  Head->right = NewNode;
  NewNode = newNode (15);
  Head->right->left = NewNode;
  NewNode = newNode (7);
  Head->right->right = NewNode;

  PrintInorder (Head);
  printf ("The max path sume is %d\n", maxPathSum (Head));
  PrintInorder (Head);

}