#include <stdio.h>
#include <stdbool.h>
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
// Given the head of a linked list and a value x, partition it such that all nodes less than x come before
// nodes greater than or equal to x.
//
// You should preserve the original relative order of the nodes in each of the two partitions.
//
// Input: head = [1,4,3,2,5,2], x = 3
// Output: [1,2,2,4,3,5]
//
struct ListNode* partition(struct ListNode* head, int x){

  struct ListNode DummyBefore;
  struct ListNode DummyAfter;
  struct ListNode *NodeBefore;
  struct ListNode *NodeAfter;
  struct ListNode *Next;

  if (head == NULL || head->next == NULL) {
    return head;
  }
  DummyBefore.next = NULL;
  DummyAfter.next = NULL;

  while (head != NULL) {
    if (head->val <  x) {
      if (DummyBefore.next == NULL) {
        NodeBefore = head;
        DummyBefore.next = NodeBefore;
      } else {
        NodeBefore->next = head;
        NodeBefore = head;
      }
    } else {
      if (DummyAfter.next == NULL) {
        NodeAfter = head;
        DummyAfter.next = NodeAfter;
      } else {
        NodeAfter->next = head;
        NodeAfter = head;
      }
    }
    head = head->next;
  }

  if (DummyAfter.next != NULL) {
    NodeAfter->next = NULL;
  }

  if (DummyBefore.next != NULL) {
    NodeBefore->next = DummyAfter.next;
  } else {
    DummyBefore.next = DummyAfter.next;
  }
  return DummyBefore.next;
}



int
main (
  void
  )
{
  struct ListNode Head1 = {1};
  struct ListNode Node11 = {4};
  struct ListNode Node12 = {3};
  struct ListNode Node13 = {2};
  struct ListNode Node14 = {5};
  struct ListNode Node15 = {2};
  struct ListNode Head2 = {2};
  struct ListNode Node21 = {1};
  struct ListNode *Node;

  InsertNode (&Head1, &Node11);
  InsertNode (&Head1, &Node12);
  InsertNode (&Head1, &Node13);
  InsertNode (&Head1, &Node14);
  InsertNode (&Head1, &Node15);

  printf ("\nprint nodes ...\n");
  PrintList (&Head1);
  Node = partition (&Head1, 3);
  printf ("\nprint nodes ...\n");
  PrintList (Node);

  InsertNode (&Head2, &Node21);
  printf ("\nprint nodes ...\n");
  PrintList (&Head2);
  Node = partition (&Head2, 2);
  printf ("\nprint nodes ...\n");
  PrintList (Node);

  return 0;
}