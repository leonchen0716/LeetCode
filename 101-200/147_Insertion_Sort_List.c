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


#if 0
struct ListNode* insertionSortList(struct ListNode* head){
  struct ListNode Dummy1;
  struct ListNode Dummy2;
  struct ListNode *Min;
  struct ListNode *MinPrev;
  struct ListNode *Node;
  struct ListNode *Prev;
  struct ListNode *NewLast;

  //
  // This is not inserstion sort, this is selection sort.
  // Need rewrite solution to fit the problem requirement.
  //
  if (head == NULL || head->next == NULL) {
    return head;
  }
  Dummy1.next = head;
  Dummy2.next = NULL;

  while (Dummy1.next != NULL) {
    //
    // try to find Min node first.
    //

    Node    = Dummy1.next;
    Prev    = Node;
    MinPrev = NULL;
    Min     = Node;

    Node    = Node->next;
    while (Node != NULL) {
      if (Node->val < Min->val) {
        MinPrev = Prev;
        Min     = Node;
      }
      Prev = Node;
      Node = Node->next;
    }

    //
    // Remove min node from original list.
    //
    if (MinPrev == NULL) {
      Dummy1.next = Min->next;
//      printf ("value in Min is %d\n", Min->val);
    } else {
      MinPrev->next = Min->next;
//      printf ("value in MinPrev is %d and value in Min is %d\n", MinPrev->val, Min->val);
    }
//    PrintList (Dummy1.next);
    //
    // Insert Min node to new list
    //
    if (Dummy2.next == NULL) {
      Dummy2.next = Min;
      Min->next = NULL;
      NewLast = Min;
    } else {
      NewLast->next = Min;
      Min->next = NULL;
      NewLast = Min;
    }
  }
  return Dummy2.next;
}
#endif

//
// Given the head of a singly linked list, sort the list using insertion sort, and return the sorted list's head.
//
// The steps of the insertion sort algorithm:
//
// 1. Insertion sort iterates, consuming one input element each repetition and growing a sorted output list.
// 2. At each iteration, insertion sort removes one element from the input data, finds the location it belongs
//    within the sorted list and inserts it there.
// 3. It repeats until no input elements remain.
//
// The following is a graphical example of the insertion sort algorithm. The partially sorted list (black) initially
// contains only the first element in the list. One element (red) is removed from the input data and inserted in-place
// into the sorted list with each iteration.
//
// Runtime 34 ms
// Beats 22.92% of users with C
// Memory 6.41 MB
// Beats 64.48% of users with C
//
struct ListNode* insertionSortList(struct ListNode* head){
  struct ListNode Dummy1;
  struct ListNode Dummy2;
  struct ListNode *Node;
  struct ListNode *Temp;

  if (head == NULL || head->next == NULL) {
    return head;
  }
  //
  // Not only the perfromance issue. the original solution doesn't fit problem reqirement.
  // The requirement is using insertion sort but it uses selection sort.
  // Using inserstion method rewrite the solution again.
  //
  Dummy1.next = head;
  Dummy2.next = NULL;

  while (Dummy1.next != NULL) {
    Node =  Dummy1.next;
    Dummy1.next = Dummy1.next->next;
    if (Dummy2.next == NULL) {
      Node->next = NULL;
      Dummy2.next = Node;
    } else {
      Temp = &Dummy2;
      while (Temp != NULL) {
        if (Temp->next == NULL || Temp->next->val >= Node->val) {
          Node->next = Temp->next;
          Temp->next = Node;
          break;
        }
        Temp = Temp->next;
      }
    }
  }
  return Dummy2.next;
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

  NewNode = insertionSortList (&Head1);
  printf ("\nprint new nodes ...\n");
  PrintList (NewNode);


  InsertNode (&Head2, &Node21);
  InsertNode (&Head2, &Node22);
  InsertNode (&Head2, &Node23);
  InsertNode (&Head2, &Node24);
  printf ("\nprint nodes ...\n");
  PrintList (&Head2);

  NewNode = insertionSortList (&Head2);
  printf ("\nprint new nodes ...\n");
  PrintList (NewNode);
}