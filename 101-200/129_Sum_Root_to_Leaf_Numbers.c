#include <stdio.h>
#include <stdbool.h>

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

#if 0

int Record[12];
int Result;

void UpdateResult (int UsedSize) {
  int Index;
  int Current;

  Current = 0;
  for (Index = 0; Index <  UsedSize; Index++) {
    Current = Current * 10 + Record[Index];
  }
  Result += Current;
}

void sumNumbersHelper (struct TreeNode* Node, int UsedSize) {

  Record[UsedSize] = Node->val;
  if (Node->left != NULL) {
    sumNumbersHelper (Node->left,  UsedSize + 1);
  }
  if (Node->right != NULL) {
    sumNumbersHelper (Node->right, UsedSize + 1);
  }
  if (Node->left == NULL && Node->right == NULL) {
    Record[UsedSize++] = Node->val;
    UpdateResult (UsedSize);
  }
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
// You are given the root of a binary tree containing digits from 0 to 9 only.
//
// Each root-to-leaf path in the tree represents a number.
//
// For example, the root-to-leaf path 1 -> 2 -> 3 represents the number 123.
// Return the total sum of all root-to-leaf numbers. Test cases are generated so that the answer will fit in a 32-bit integer.
//
// A leaf node is a node with no children.
//
// Input: root = [1,2,3]
// Output: 25
// Explanation:
// The root-to-leaf path 1->2 represents the number 12.
// The root-to-leaf path 1->3 represents the number 13.
// Therefore, sum = 12 + 13 = 25.
//
// Input: root = [4,9,0,5,1]
// Output: 1026
// Explanation:
// The root-to-leaf path 4->9->5 represents the number 495.
// The root-to-leaf path 4->9->1 represents the number 491.
// The root-to-leaf path 4->0 represents the number 40.
// Therefore, sum = 495 + 491 + 40 = 1026.
//
int sumNumbers(struct TreeNode* root){
  int UsedSize;

  if (root == NULL) {
    return 0;
  }
  UsedSize = 0;
  Result = 0;
  sumNumbersHelper (root, 0);
  return Result;
}
#endif

#if 1
void sumNumbersHelper (struct TreeNode* Node, int CurrentValue, int *Result) {

  CurrentValue = CurrentValue * 10 + Node->val;
  if (Node->left != NULL) {
    sumNumbersHelper (Node->left, CurrentValue, Result);
  }
  if (Node->right != NULL) {
    sumNumbersHelper (Node->right, CurrentValue, Result);
  }
  if (Node->left == NULL && Node->right == NULL) {
    *Result += CurrentValue;
  }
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
// You are given the root of a binary tree containing digits from 0 to 9 only.
//
// Each root-to-leaf path in the tree represents a number.
//
// For example, the root-to-leaf path 1 -> 2 -> 3 represents the number 123.
// Return the total sum of all root-to-leaf numbers. Test cases are generated so that the answer will fit in a 32-bit integer.
//
// A leaf node is a node with no children.
//
// Input: root = [1,2,3]
// Output: 25
// Explanation:
// The root-to-leaf path 1->2 represents the number 12.
// The root-to-leaf path 1->3 represents the number 13.
// Therefore, sum = 12 + 13 = 25.
//
// Input: root = [4,9,0,5,1]
// Output: 1026
// Explanation:
// The root-to-leaf path 4->9->5 represents the number 495.
// The root-to-leaf path 4->9->1 represents the number 491.
// The root-to-leaf path 4->0 represents the number 40.
// Therefore, sum = 495 + 491 + 40 = 1026.
//
//
// Runtime 0 ms
// Beats 100.00% of users with C
// Memory 5.94 MB
// Beats 55.67% of users with C
//
int sumNumbers(struct TreeNode* root){
  int Result;

  //
  // Compare with original solution, it is possible to reduce array to store the node information.
  // If so, we can also remove module variables in this solution.
  //
  if (root == NULL) {
    return 0;
  }
  Result = 0;
  sumNumbersHelper (root, 0, &Result);
  return Result;
}
#endif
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
  NewNode = newNode (3);
  Node->right = NewNode;
  printf ("The value is %d\n", sumNumbers (Node));

  Node = NULL;
  Node = insert (Node, 4);
  NewNode = newNode (9);
  Node->left = NewNode;
  NewNode = newNode (5);
  Node->left->left = NewNode;
  NewNode = newNode (1);
  Node->left->right = NewNode;
  NewNode = newNode (0);
  Node->right = NewNode;
  NewNode = newNode (7);
  Node->right->left = NewNode;
  NewNode = newNode (8);
  Node->right->left->right = NewNode;
  printf ("The value is %d\n", sumNumbers (Node));

  Node = NULL;
  Node = insert (Node, 1);
  NewNode = newNode (2);
  Node->left = NewNode;
  NewNode = newNode (3);
  Node->left->left = NewNode;
  printf ("The value is %d\n", sumNumbers (Node));

  Node = NULL;
  Node = insert (Node, 1);
  NewNode = newNode (2);
  Node->right = NewNode;
  NewNode = newNode (3);
  Node->right->right = NewNode;
  printf ("The value is %d\n", sumNumbers (Node));

}


