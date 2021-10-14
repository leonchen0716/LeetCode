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
//
// Input: head = [1,2,3,4,5], k = 3
// Output: [3,2,1,4,5]
// Input: head = [1,2,3,4,5], k = 2
// Output: [2,1,4,3,5]
//
//
struct ListNode* reverseKGroup(struct ListNode* head, int k){
  struct ListNode     DummyHead;
  struct ListNode    *PreGroup;
  struct ListNode    *CurrentNode;
  struct ListNode    *Node;
  struct ListNode    *NextNode;
  struct ListNode    *PreNode;
  int                Index;

  if (head == NULL || head->next == NULL || k == 1) {
    return head;
  }
  //
  // return head directly if needn't do any change.
  //
  Node = head;
  for (Index = 1; Index < k; Index++) {
    if (Node == NULL || Node->next == NULL) {
      return head;
    }
    Node = Node->next;
  }
  PreGroup = &DummyHead;
  Node = head;
  PreNode = NULL;
  while (true) {
    CurrentNode = Node;
    //
    // Make sure the length is long enough.
    //
    for (Index = 1; Index < k; Index++) {
      if (Node == NULL || Node->next == NULL) {
        return DummyHead.next;
      }
      Node = Node->next;
    }
    Node = CurrentNode;
    //
    // reverse the linked list by k count.
    //
    for (Index = 0; Index < k; Index++) {
      NextNode = CurrentNode->next;
      CurrentNode->next = PreNode;
      PreNode = CurrentNode;
      CurrentNode = NextNode;
    }
    //
    // 1. pre group next to node,
    // 2. last node next to next group.
    // 3. Set pre group for next loop
    // 4. set Node for next loop.
    //
    PreGroup->next  = PreNode;
    Node->next     = CurrentNode;
    PreGroup       = Node;
    Node           = CurrentNode;
  }
}

int
main (
  void
  )
{

  struct ListNode Head1 = {1};
  struct ListNode Node11 = {2};
  struct ListNode Node12 = {3};
  struct ListNode Node13 = {4};
  struct ListNode Node14 = {5};
  struct ListNode *Node;
  struct ListNode *Head;

  InsertNode (&Head1, &Node11);
  InsertNode (&Head1, &Node12);
  InsertNode (&Head1, &Node13);
  InsertNode (&Head1, &Node14);
  printf ("\nprint nodes ...\n");
  for (Node = &Head1; Node != NULL; Node= Node->next) {
    printf ("%d  ", Node->val);
  }
  Head = reverseKGroup (&Head1, 2);
  printf ("\nprint nodes ...\n");
  for (Node = Head; Node != NULL; Node= Node->next) {
    printf ("%d  ", Node->val);
  }



}