#include <stdio.h>

struct TreeNode {
   int val;
   struct TreeNode *left;
   struct TreeNode *right;
  };
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     struct TreeNode *left;
 *     struct TreeNode *right;
 * };
 */
struct TreeNode* pruneTree(struct TreeNode* root){

  if (root == NULL) {
    return NULL;
  }
  root->left  = pruneTree (root->left);
  root->right = pruneTree (root->right);
  if (root->val == 0 && root->left == NULL && root->right == NULL) {
    return NULL;
  }
  return root;
}

struct TreeNode* newNode(int key)
{
    struct TreeNode* node = (struct TreeNode*)
                        malloc(sizeof(struct TreeNode));
    node->val   = key;
    node->left   = NULL;
    node->right  = NULL;
    return(node);
}

// Recursive function to insert a key in the subtree rooted
// with node and returns the new root of the subtree.
struct TreeNode* insert (struct TreeNode* node, int key)
{
    /* 1.  Perform the normal BST insertion */
    if (node == NULL)
        return(newNode(key));

    if (key < node->val)
        node->left  = insert(node->left, key);
    else if (key > node->val)
        node->right = insert(node->right, key);
    else // Equal keys are not allowed in BST
        return node;

    /* return the (unchanged) node pointer */
    return node;
}

// A utility function to print preorder traversal
// of the tree.
// The function also prints height of every node
void preOrder(struct TreeNode *root)
{
    if(root != NULL)
    {
        printf("%d ", root->val);
        preOrder(root->left);
        preOrder(root->right);
    }
}

// A utility function to print Inorder traversal
// of the tree.
// The function also prints height of every node
void InOrder(struct TreeNode *root)
{
    if(root != NULL)
    {
        InOrder(root->left);
        printf("%d ", root->val);
        InOrder(root->right);
    }
}

// A utility function to print Postorder traversal
// of the tree.
// The function also prints height of every node
void PostOrder(struct TreeNode *root)
{
    if(root != NULL)
    {
        PostOrder(root->left);
        PostOrder(root->right);
        printf("%d ", root->val);
    }
}

printall (struct TreeNode *root) {
  printf ("\nStart Print all...\n");
  preOrder (root);
  printf ("\n");
  InOrder (root);
  printf ("\n");
  PostOrder (root);
  printf ("\n");
}

main (
  void
  )
{
  struct TreeNode *root = NULL;

  root = insert(root, 10);
  printall (root);
  root = insert(root, 20);
  printall (root);
  root = insert(root, 30);
  printall (root);
  root = insert(root, 50);
  printall (root);
  root = insert(root, 25);
  printall (root);
  root = insert(root, 0);
  printall (root);
  root = pruneTree (root);
  printall (root);

}