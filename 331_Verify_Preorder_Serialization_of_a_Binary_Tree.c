#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

//
// One way to serialize a binary tree is to use preorder traversal. When we encounter a non-null node,
// we record the node's value. If it is a null node, we record using a sentinel value such as '#'.
//
//
// For example, the above binary tree can be serialized to the string "9,3,4,#,#,1,#,#,2,#,6,#,#",
// where '#' represents a null node.
//
// Given a string of comma-separated values preorder, return true if it is a correct preorder
// traversal serialization of a binary tree.
//
// It is guaranteed that each comma-separated value in the string must be either an integer or a
// character '#' representing null pointer.
//
// You may assume that the input format is always valid.
//
// For example, it could never contain two consecutive commas, such as "1,,3".
// Note: You are not allowed to reconstruct the tree.
//
// Input: preorder = "9,3,4,#,#,1,#,#,2,#,6,#,#"
// Output: true
//
// Input: preorder = "1,#"
// Output: false
//
// Input: preorder = "9,#,#,1"
// Output: false
//
// Runtime: 0 ms
// Memory Usage: 6.1 MB
//
bool isValidSerialization(char * preorder){
  int  Diff;

  //
  // Excelent explanation from leetcode:
  // https://leetcode.com/problems/verify-preorder-serialization-of-a-binary-tree/discuss/78551/7-lines-Easy-Java-Solution
  //
  // Some used stack. Some used the depth of a stack. Here I use a different
  // perspective. In a binary tree, if we consider null as leaves, then
  //
  // all non-null node provides 2 outdegree and 1 indegree (2 children and 1 parent), except root
  // all null node provides 0 outdegree and 1 indegree (0 child and 1 parent).
  // Suppose we try to build this tree. During building, we record the difference between out degree
  // and in degree diff = outdegree - indegree. When the next node comes, we then decrease diff by 1,
  // because the node provides an in degree. If the node is not null, we increase diff by 2, because
  // it provides two out degrees. If a serialization is correct, diff should never be negative and
  // diff will be zero when finished.
  //
  Diff = 1;
  while (true) {
//    printf ("Diff in loop is %d\n", Diff);
    if (--Diff < 0) {
      return false;
    }
    if (*preorder != '#') {
      Diff += 2;
    }
    while (*preorder != ',' && *preorder != 0) {
      preorder++;
    }
    if (*preorder == 0) {
      break;
    }
    preorder++;
  }
  return Diff == 0;

}

int
main (
  void
  )
{
  int Nums1[2] = {1,3};
  int Nums2[3] = {1, 5, 10};
  int Nums3[3] = {1, 2, 2};
  int Nums4[5] = {1, 2, 4, 13, 43};


  printf ("Is preorder string ? %s\n", isValidSerialization ("9,3,4,#,#,1,#,#,2,#,6,#,#") ? "True" : "False");
  printf ("Is preorder string ? %s\n", isValidSerialization ("1,#") ? "True" : "False");
  printf ("Is preorder string ? %s\n", isValidSerialization ("9,#,#,1") ? "True" : "False");
  printf ("Is preorder string ? %s\n", isValidSerialization ("9,3,4,#,#,13,#,#,2,#,6,#,#") ? "True" : "False");
}








