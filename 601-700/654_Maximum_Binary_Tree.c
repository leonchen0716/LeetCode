#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

void InOrder2(struct TreeNode *root, int Deepth) {
    if(root != NULL)
    {
        InOrder2(root->left, Deepth + 1);
        printf("The deepth is %d and the value is %d\n", Deepth, root->val);
        InOrder2(root->right,Deepth + 1);
    }
}

void PrintInorder (struct TreeNode *root) {
  printf ("\n");
  InOrder2 (root, 0);
  printf ("\n");
}

//
// You are given an integer array nums with no duplicates. A maximum binary tree can be
// built recursively from nums using the following algorithm:
//
// Create a root node whose value is the maximum value in nums.
// Recursively build the left subtree on the subarray prefix to the left of the maximum value.
// Recursively build the right subtree on the subarray suffix to the right of the maximum value.
// Return the maximum binary tree built from nums.
//
// Runtime: 83 ms
// Memory Usage: 27.2 MB
//
struct TreeNode* constructMaximumBinaryTree(int* nums, int numsSize){
  int               Index;
  int               MaxIndex;
  struct TreeNode   *Node;

  if (numsSize == 0) {
    return NULL;
  }
  MaxIndex = 0;
  for (Index = 1; Index < numsSize; Index++) {
    if (nums[MaxIndex] < nums[Index]) {
      MaxIndex = Index;
    }
  }
  Node = malloc (sizeof(struct TreeNode));
  Node->val = nums[MaxIndex];

  Node->left  = constructMaximumBinaryTree (nums, MaxIndex);
  Node->right = constructMaximumBinaryTree (nums + MaxIndex + 1, numsSize - MaxIndex - 1);
  return Node;
}
//
//Example 1:
//Input: nums = [3,2,1,6,0,5]
//Output: [6,3,5,null,2,0,null,null,1]
//Explanation: The recursive calls are as follow:
//- The largest value in [3,2,1,6,0,5] is 6. Left prefix is [3,2,1] and right suffix is [0,5].
//    - The largest value in [3,2,1] is 3. Left prefix is [] and right suffix is [2,1].
//        - Empty array, so no child.
//        - The largest value in [2,1] is 2. Left prefix is [] and right suffix is [1].
//            - Empty array, so no child.
//            - Only one element, so child is a node with value 1.
//    - The largest value in [0,5] is 5. Left prefix is [0] and right suffix is [].
//        - Only one element, so child is a node with value 0.
//        - Empty array, so no child.
//
//Example 2:
//Input: nums = [3,2,1]
//Output: [3,null,2,null,1]

void
main (
  void
  )
{
  int Nums1[] = {3,2,1,6,0,5};
  int Nums2[] = {3,2,1};
  struct TreeNode  *Root;

  Root = constructMaximumBinaryTree (Nums1, 6);
  PrintInorder (Root);
  Root = constructMaximumBinaryTree (Nums2, 3);
  PrintInorder (Root);

}

