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

//struct TreeNode* BuildTreeHelper(int* preorder, int* inorder, int preorderStart, int preorderEnd, int inorderStart, int inorderEnd){
//  struct TreeNode*    Node;
//  int    Index;
//
//  if (preorderStart > preorderEnd || inorderStart > inorderEnd) {
//    return NULL;
//  }
//  Node = (struct TreeNode*)malloc(sizeof(struct TreeNode));
//  Node->val = preorder[preorderStart];
//  for (Index = inorderStart; Node->val != inorder[Index] && Index <= inorderEnd; Index++);
//  Node->left  = BuildTreeHelper (
//                  preorder,
//                  inorder,
//                  preorderStart + 1,
//                  preorderEnd,
//                  inorderStart,
//                  Index - 1
//                  );
//  Node->right = BuildTreeHelper (
//                  preorder,
//                  inorder,
//                  preorderStart + Index - inorderStart  + 1,
//                  preorderEnd,
//                  Index + 1,
//                  inorderEnd
//                  );
//
//  return Node;
//}
//
//
//struct TreeNode* buildTree(int* preorder, int preorderSize, int* inorder, int inorderSize){
//    return BuildTreeHelper (preorder, inorder, 0, preorderSize - 1, 0, inorderSize - 1);
//}


//
// solution from leetcode and it is better than mine.
// 1. 6 parameters vs 4 parameters
// 2. Remove unnecessary check in while loop.
// Good.
//
struct TreeNode* buildTree(int* preorder, int preorder_size, int* inorder, int inorder_size) {
    if (preorder_size == 0) {
        return NULL;
    }

    struct TreeNode *root = malloc(sizeof(struct TreeNode));
    root->val = preorder[0];

    /*
     * We know root exists in our inorder array, so we can find the size of the left subtree by searching for it
     */
    int left_size = 0;
    while (inorder[left_size] != root->val) {
        left_size++;
    }
    int right_size = preorder_size - left_size - 1;

    /*
     * So we can find our left subtree:
     *      (preorder[0], preorder[left_size]]
     *      [inorder[0], inorder[left_size])
     * and our right subtree:
     *      (preorder[left_size], preorder[preorder_size])
     *      (inorder[left_size], inorder[inorder_size])
     */
    root->left = buildTree(preorder + 1, left_size, inorder, left_size);
    root->right = buildTree(preorder + left_size + 1, right_size, inorder + left_size + 1, right_size);

    return root;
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
  int InOrder[5] = {9,3,15,20,7};
//  int InOrder[2] = {1,2};
//  int PreOrder[2] = {2,1};


  Node = buildTree (PreOrder, sizeof (PreOrder) / sizeof (PreOrder[0]), InOrder, sizeof (InOrder) / sizeof (InOrder[0]));
  PrintInorder (Node);

//  Node = NULL;
//  Node = insert (Node, 3);
//  NewNode = newNode (9);
//  Node->left = NewNode;
//  NewNode = newNode (20);
//  Node->right = NewNode;
//  NewNode = newNode (15);
//  Node->right->left = NewNode;
//  NewNode = newNode (7);
//  Node->right->right = NewNode;
//////  NewNode = newNode (4);
//////  Node->left->right = NewNode;
//////  Node->right->right = NewNode;
//  PrintInorder (Node);
//  printf ("The Deepth is %d\n", maxDepth (Node));
////  ReturnBuffer = levelOrder (Node, &ReturnSize, &ReturnColSizes);
////  PrintDoulbePointer (ReturnBuffer, ReturnSize, ReturnColSizes);
//  Node = NULL;
//  Node = insert (Node, 1);
//  NewNode = newNode (2);
//  Node->left = NewNode;
//  NewNode = newNode (3);
//  Node->left->left = NewNode;
//  NewNode = newNode (4);
//  Node->left->left->left = NewNode;
//  NewNode = newNode (5);
//  Node->left->left->left->left = NewNode;
//
//  PrintInorder (Node);
//  printf ("The Deepth is %d\n", maxDepth (Node));
////  printf ("Is Symmetric ? %s\n", isSymmetric (Node) ? "True" : "False");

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