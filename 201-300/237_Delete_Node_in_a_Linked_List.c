#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

struct ListNode {
    int val;
    struct ListNode *next;
};


PrintList (struct ListNode* Head) {
  struct ListNode  *Node;

  printf ("\n");
  for (Node = Head; Node != NULL; Node= Node->next) {
    printf ("%d  ", Node->val);
  }
  printf ("\n");
}

/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     struct ListNode *next;
 * };
 */


void InsertNode (struct ListNode* Head, struct ListNode* Node) {
   if (Head == NULL) {
     return;
   }
   while (Head->next != NULL) {
     Head = Head->next;
   }
   Head->next = Node;
}

struct ListNode * NewNode (int Val) {
  struct ListNode *NewNode;

  NewNode = (struct ListNode *)malloc (sizeof(struct ListNode));
  NewNode->val  = Val;
  NewNode->next = NULL;

  return NewNode;
}
//
// Write a function to delete a node in a singly-linked list. You will not be given
// access to the head of the list, instead you will be given access to the node to
// be deleted directly.
//
// It is guaranteed that the node to be deleted is not a tail node in the list.
//
// Input: head = [4,5,1,9], node = 5
// Output: [4,1,9]
// Explanation: You are given the second node with value 5, the linked list should become 4 -> 1 -> 9 after calling your function.
//
// Input: head = [4,5,1,9], node = 1
// Output: [4,5,9]
// Explanation: You are given the third node with value 1, the linked list should become 4 -> 5 -> 9 after calling your function.
//
// Input: head = [1,2,3,4], node = 3
// Output: [1,2,4]
//
// Input: head = [0,1], node = 0
// Output: [1]
//
// Input: head = [-3,5,-99], node = -3
// Output: [5,-99]
//
// Runtime: 4 ms
// Memory Usage: 6.5 MB
//
void deleteNode(struct ListNode* node) {
  //
  // In fact, this question doesn't want to delete this node.
  // Instead, we just move next node's val and next pointer to the node
  // and the node is deleted naturally.
  //
  node->val = node->next->val;
  node->next = node->next->next;
}

int
main (
  void
  )
{
  struct ListNode   *Head;


  Head = NewNode (4);
  InsertNode (Head, NewNode (5));
  InsertNode (Head, NewNode (1));
  InsertNode (Head, NewNode (9));

  deleteNode (Head->next);
  PrintList (Head);

  Head = NewNode (4);
  InsertNode (Head, NewNode (5));
  InsertNode (Head, NewNode (1));
  InsertNode (Head, NewNode (9));

  deleteNode (Head->next->next);
  PrintList (Head);
}



