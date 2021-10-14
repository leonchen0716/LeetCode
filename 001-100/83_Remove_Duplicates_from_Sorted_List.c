#include <stdio.h>
#include <stdbool.h>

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


struct ListNode* deleteDuplicates(struct ListNode* head){

  struct ListNode  *Current;

  if (head == NULL || head->next == NULL) {
    return head;
  }
  Current = head;

  while (Current->next != NULL) {
    if (Current->val == Current->next->val) {
      Current->next = Current->next->next;
    } else {
      Current = Current->next;
    }
  }

  return head;
}

int
main (
  void
  )
{

  struct ListNode Head1 = {1};
  struct ListNode Node11 = {1};
  struct ListNode Node12 = {1};
  struct ListNode Node13 = {2};
  struct ListNode Node14 = {2};
  struct ListNode Node15 = {3};
  struct ListNode Node16 = {5};
  struct ListNode Node17 = {5};
  struct ListNode *Node;
  struct ListNode *Head;

  InsertNode (&Head1, &Node11);
  InsertNode (&Head1, &Node12);
  InsertNode (&Head1, &Node13);
  InsertNode (&Head1, &Node14);
  InsertNode (&Head1, &Node15);
  InsertNode (&Head1, &Node16);
  InsertNode (&Head1, &Node17);

  printf ("\nprint nodes ...\n");
  for (Node = &Head1; Node != NULL; Node= Node->next) {
    printf ("%d  ", Node->val);
  }
  Head = deleteDuplicates (&Head1);

  printf ("\nprint nodes ...\n");
  for (Node = Head; Node != NULL; Node= Node->next) {
    printf ("%d  ", Node->val);
  }
}