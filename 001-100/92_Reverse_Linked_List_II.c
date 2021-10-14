#include <stdio.h>

struct ListNode {
    int val;
    struct ListNode *next;
};

/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     struct ListNode *next;
 * };
 */

PrintList (struct ListNode* Head) {
  struct ListNode  *Node;

  printf ("\n");
  for (Node = Head; Node != NULL; Node= Node->next) {
    printf ("%d  ", Node->val);
  }
  printf ("\n");
}


void InsertNode (struct ListNode* Head, struct ListNode* Node) {
   if (Head == NULL) {
     return;
   }
   while (Head->next != NULL) {
     Head = Head->next;
   }
   Head->next = Node;
}

/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     struct ListNode *next;
 * };
 */
//
//
//  Given the head of a singly linked list and two integers left and right where left <= right,
//  reverse the nodes of the list from position left to position right, and return the reversed
//  list.
//
//  Input: head = [1,2,3,4,5], left = 2, right = 4
//  Output: [1,4,3,2,5]
//

struct ListNode* reverseBetween(struct ListNode* head, int left, int right){
  struct ListNode  dummyHead;
  struct ListNode  *Pre;
  struct ListNode  *OrgPre;
  struct ListNode  *Node;
  struct ListNode  *Next;
  struct ListNode  *Temp;
  int    Deepth;
  int    Index;

  if (head == NULL || head->next == NULL) {
    return head;
  }
  dummyHead.next = head;
  Pre = &dummyHead;
  //
  // Find the previous node to be reversed.
  //
  for (Index = 1, Pre = &dummyHead; (Pre != NULL && Index < left); Pre = Pre->next, Index++);
  if (Pre == NULL) {
    return dummyHead.next;
  }
  //
  // Store the first node to be reversed and the next in the node will next to the end of reversed item.
  //
  Node = Pre->next;
  OrgPre = Node;
  if (Node == NULL || Node->next == NULL) {
    return dummyHead.next;
  }
  //
  // Reverse every item in the ranges.
  //
  Index++;
  for (Node = Node->next; (Node != NULL && Index <= right); Index++) {
    Next = Node->next;
    Temp = Pre->next;
    Pre->next = Node;;
    Node->next = Temp;
    Node = Next;
  }
  //
  // update the next to the end of reversed item.
  //
  OrgPre->next = Node;

  return dummyHead.next;
}

int
main (
  void
  )
{

  struct ListNode Head = {1};
  struct ListNode Node1 = {2};
  struct ListNode Node2 = {3};
  struct ListNode Node3 = {4};
  struct ListNode Node4 = {5};
  struct ListNode *Node;
  struct ListNode Head2= {5};
  struct ListNode Node21 = {2};

  InsertNode (&Head, &Node1);
  InsertNode (&Head, &Node2);
  InsertNode (&Head, &Node3);
  InsertNode (&Head, &Node4);

  printf ("\nprint nodes ...\n");
  PrintList (&Head);
  Node = reverseBetween(&Head, 1, 4);

  printf ("\nprint nodes ...\n");
  for (; Node != NULL; Node= Node->next) {
    printf ("%d  ", Node->val);
  }

  InsertNode (&Head2, &Node21);
  printf ("\nprint nodes ...\n");
  PrintList (&Head2);
  Node = reverseBetween(&Head2, 1, 1);

  printf ("\nprint nodes ...\n");
  for (; Node != NULL; Node= Node->next) {
    printf ("%d  ", Node->val);
  }
//  InsertNode (&Head2, &Node21);
//  InsertNode (&Head2, &Node22);
//
//  printf ("\nprint nodes ...\n");
//  for (Node = &Head2; Node != NULL; Node= Node->next) {
//    printf ("%d  ", Node->val);
//  }
//  Node = rotateRight(&Head2, 4);
//
//  printf ("\nprint nodes ...\n");
//  for (; Node != NULL; Node= Node->next) {
//    printf ("%d  ", Node->val);
//  }
}