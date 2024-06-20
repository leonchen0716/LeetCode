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

#if 0
//
// Given the head of a singly linked list, reverse the list, and return the reversed list.
//
// Input: head = [1,2,3,4,5]
// Output: [5,4,3,2,1]
//
// Input: head = [1,2]
// Output: [2,1]
//
// Input: head = [1,2]
// Output: [2,1]
//
// Runtime: 4 ms
// Memory Usage: 6.3 MB
//
struct ListNode* reverseList(struct ListNode* head){
  struct ListNode* NewHead;
  struct ListNode* Node;

  if (head == NULL) {
    return NULL;
  }
  NewHead = head;
  head = head->next;
  NewHead->next = NULL;
  Node = NewHead;
  while (head != NULL) {
    NewHead = head;
    head = head->next;
    NewHead->next = Node;
    Node = NewHead;
  }
  return NewHead;
}
#endif
//
// Given the head of a singly linked list, reverse the list, and return the reversed list.
//
// Input: head = [1,2,3,4,5]
// Output: [5,4,3,2,1]
//
// Input: head = [1,2]
// Output: [2,1]
//
// Input: head = [1,2]
// Output: [2,1]
//
// Runtime: 4 ms
// Memory Usage: 6.3 MB
//
struct ListNode* reverseList(struct ListNode* head){
  struct ListNode  DummyList;
  struct ListNode  *Node;
  struct ListNode  *Next;

  if (head == NULL) {
    return NULL;
  }
  DummyList.next = NULL;
  Node = head;
  while (Node != NULL) {
    Next = Node->next;
    Node->next = DummyList.next;
    DummyList.next = Node;
    Node = Next;
  }
  return DummyList.next;
}


void
main (
  void
  )
{
  struct ListNode  *Head;

  Head = NewNode (1);
  InsertNode (Head, NewNode (2));
  InsertNode (Head, NewNode (3));
  InsertNode (Head, NewNode (4));
  InsertNode (Head, NewNode (5));

  PrintList (Head);
  Head = reverseList (Head);
  PrintList (Head);

  Head = NewNode (1);
  InsertNode (Head, NewNode (2));

  PrintList (Head);
  Head = reverseList (Head);
  PrintList (Head);

  PrintList (NULL);
  Head = reverseList (NULL);
  PrintList (Head);
}