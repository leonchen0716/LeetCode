#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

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
struct TreeNode* CreateNode(int val)
{
    struct TreeNode* node = (struct TreeNode*)
                        malloc(sizeof(struct TreeNode));
    node->val   = val;
    node->left   = NULL;
    node->right  = NULL;
    return(node);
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

struct TreeNode  *mCla;
int              mDeepest = 0;

int GetLcaDepth (struct TreeNode* root, int Deepth) {
  int Left;
  int Right;

  if (mDeepest < Deepth) {
    mDeepest = Deepth;
  }
  if (root == NULL) {
    return Deepth;
  }
  Left  = GetLcaDepth (root->left,  Deepth + 1);
  Right = GetLcaDepth (root->right, Deepth + 1);

  if (Left == mDeepest && Right == mDeepest) {
    mCla = root;
  }
  return Left > Right ? Left : Right;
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
// Given the root of a binary tree, return the lowest common ancestor of its deepest leaves.
//
// Recall that:
//
// The node of a binary tree is a leaf if and only if it has no children
// The depth of the root of the tree is 0. if the depth of a node is d, the depth
// of each of its children is d + 1.
// The lowest common ancestor of a set S of nodes, is the node A with the largest
// depth such that every node in S is in the subtree with root A.
//
// Constraints:
//
// The number of nodes in the tree will be in the range [1, 1000].
// 0 <= Node.val <= 1000
// The values of the nodes in the tree are unique.
//
// Runtime   0  ms       Beats  100.00%
//
// Memory    12.96 MB    Beats  50.00%
//
struct TreeNode* lcaDeepestLeaves(struct TreeNode* root) {
  mCla     = NULL;
  mDeepest = 0;
  GetLcaDepth (root, 0);
  return mCla;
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


  //
  //Example 1:
  //
  //
  //Input: root = [3,5,1,6,2,0,8,null,null,7,4]
  //Output: [2,7,4]
  //Explanation: We return the node with value 2, colored in yellow in the diagram.
  //The nodes coloured in blue are the deepest leaf-nodes of the tree.
  //Note that nodes 6, 0, and 8 are also leaf nodes, but the depth of them is 2, but the depth of nodes 7 and 4 is 3.
  //Example 2:
  //
  //Input: root = [1]
  //Output: [1]
  //Explanation: The root is the deepest node in the tree, and it's the lca of itself.
  //Example 3:
  //
  //Input: root = [0,1,3,null,2]
  //Output: [2]
  //Explanation: The deepest leaf node in the tree is 2, the lca of one node is itself.
  //
  printf ("\n\n");
  Node = NULL;
  Node = CreateNode (3);
  Node->left  = CreateNode (5);
  Node->right = CreateNode (1);
  Node->left->left   = CreateNode (6);
  Node->left->right  = CreateNode (2);
  Node->right->left  = CreateNode (0);
  Node->right->right = CreateNode (8);
  Node->left->right->left   = CreateNode (7);
  Node->left->right->right  = CreateNode (4);
  printf ("\n\nThe tree is :\n\n");
  InOrder (Node);
  NewNode = lcaDeepestLeaves (Node);
  printf ("\n\nThe LCA tree is :\n\n");
  InOrder (NewNode);






}