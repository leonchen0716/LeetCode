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

struct ListNode* mergeTwoLists (struct ListNode* l1, struct ListNode* l2){
  struct ListNode dummyHead;
  dummyHead.next = NULL;
  struct ListNode *ans = &dummyHead;

  while(l1 || l2) {
      if(l1 && l2) {
          if(l1->val <= l2->val) {
              ans->next = l1;
              l1=l1->next;
          } else {
              ans->next = l2;
              l2=l2->next;
          }
      } else if(!l1) {
          ans->next = l2;
          break;
      } else {
          ans->next = l1;
          break;
      }
      ans = ans->next;
  }
  return dummyHead.next;
}

//
// Given the head of a linked list, return the list after sorting it in ascending order.
// Example 1:
// Input: head = [4,2,1,3]
// Output: [1,2,3,4]
//
// Example 2:
// Input: head = [-1,5,3,4,0]
// Output: [-1,0,3,4,5]
//
// Example 3:
// Input: head = []
// Output: []
//
// Runtime 47 ms
// Beats 99.87% of users with C
// Memory 13.25 MB
// Beats 100.00% of users with C
//
struct ListNode* sortList(struct ListNode* head){
  struct ListNode  *Fast;
  struct ListNode  *Slow;
  struct ListNode  *Left;
  struct ListNode  *Right;

  //
  // The idea is using merge sort algorithm to sort list.
  // (1). Using fast and slow rate to partition list to Left and Right part.
  // (2). Merge Left and Right List by calling mergeTwoLists (). The function returns
  //      merged and sorted list.
  // (3). This divide and conquer algorithm.
  //

  if (head == NULL || head->next == NULL) {
    return head;
  }
  Slow = head;
  Fast = head->next;

  while (Fast != NULL && Fast->next != NULL) {
    Fast = Fast->next->next;
    Slow = Slow->next;
  }
  Right  = Slow->next;
  Left   = head;
  Slow->next = NULL;

  Left = sortList (Left);
  Right = sortList (Right);

  return mergeTwoLists(Left, Right);
}

int
main (
  void
  )
{

  struct ListNode Head1 = {4};
  struct ListNode Node11 = {2};
  struct ListNode Node12 = {1};
  struct ListNode Node13 = {3};

  struct ListNode Head2 = {-1};
  struct ListNode Node21 = {5};
  struct ListNode Node22 = {3};
  struct ListNode Node23 = {4};
  struct ListNode Node24 = {0};

  struct ListNode *NewNode;

  InsertNode (&Head1, &Node11);
  InsertNode (&Head1, &Node12);
  InsertNode (&Head1, &Node13);

  printf ("\nprint nodes ...\n");
  PrintList (&Head1);

  NewNode = sortList (&Head1);
  printf ("\nprint new nodes ...\n");
  PrintList (NewNode);


  InsertNode (&Head2, &Node21);
  InsertNode (&Head2, &Node22);
  InsertNode (&Head2, &Node23);
  InsertNode (&Head2, &Node24);
  printf ("\nprint nodes ...\n");
  PrintList (&Head2);

  NewNode = sortList (&Head2);
  printf ("\nprint new nodes ...\n");
  PrintList (NewNode);
}