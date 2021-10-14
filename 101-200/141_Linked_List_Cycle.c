#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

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
// Given head, the head of a linked list, determine if the linked list has a cycle in it.
//
// There is a cycle in a linked list if there is some node in the list that can be reached
//   again by continuously following the next pointer. Internally, pos is used to denote
//   the index of the node that tail's next pointer is connected to. Note that pos is not
//   passed as a parameter.
//
// Return true if there is a cycle in the linked list. Otherwise, return false.
//
// Input: head = [3,2,0,-4], pos = 1
// Output: true
// Explanation: There is a cycle in the linked list, where the tail connects to the 1st node (0-indexed).
//
// Input: head = [1,2], pos = 0
// Output: true
// Explanation: There is a cycle in the linked list, where the tail connects to the 0th node.
//
// Input: head = [1], pos = -1
// Output: false
// Explanation: There is no cycle in the linked list.
//
bool hasCycle(struct ListNode *head) {
  struct ListNode *Normal;
  struct ListNode *Fast;

  Fast   = head;
  Normal = head;
  while (Fast != NULL && Fast->next != NULL) {
    Normal = Normal->next;
    Fast = Fast->next->next;
    if (Fast == Normal) {
      return true;
    }
  }

  return false;
}

int
main (
  void
  )
{
  struct ListNode   *New1;
  struct ListNode   *New2;
  struct ListNode   *New3;
  struct ListNode   *New4;

  New1 = NewNode (3);
  New2 = NewNode (2);
  New3 = NewNode (0);
  New4 = NewNode (-4);

  New1->next = New2;
  New2->next = New3;
  New3->next = New4;
  New4->next = New2;

  printf ("The list has cycle %s\n", hasCycle (New1) ? "True" : "False");

  New1 = NewNode (1);
  New2 = NewNode (2);

  New1->next = New2;
  New2->next = New1;

  printf ("The list has cycle %s\n", hasCycle (New1) ? "True" : "False");

  New1 = NewNode (1);
  New1->next = NULL;

  printf ("The list has cycle %s\n", hasCycle (New1) ? "True" : "False");

  New1 = NewNode (1);
  New2 = NewNode (2);

  printf ("The list has cycle %s\n", hasCycle (New1) ? "True" : "False");
  New1->next = New2;
  New2->next = NULL;

//  PrintList (New1);
  return 0;
}