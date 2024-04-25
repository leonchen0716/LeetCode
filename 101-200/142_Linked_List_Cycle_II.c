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
struct ListNode * detectCycle(struct ListNode *head) {
  struct ListNode *Normal;
  struct ListNode *Fast;
  struct ListNode *Start;

  //
  // The speed of Fast is twice than Normal.
  // Total list length is N + M. N the part before cycle and M is in the cycle.
  // What location do fast and normal will be meet?
  // there must be a point B from 0 to M
  // in the case normal runs B + N
  //             Fast runs   (B + N) * 2 = 2B + 2N = N + M + B  -> M = B + N
  // Now, from head to the cycle start address is N and the meeting address to cycle
  // is also N. This is why this method works.
  //
  // For normal case:
  // we can seperate a cycle to 3 parts. Because fast is double speed as slow. and we don't know
  // how many cycles they will encounter. set the cycle count is n to encounter for slow case.
  // The Slow will be X + n * Y + (n - 1) * Z
  // The Fast will be 2 * X + (2 * n * Y) + 2 * (n - 1) * Z = X + m * Y + (m - 1) * Z
  // so X = (m - (2 * n)) * Y + (m - (2 * n) + 1) * Z
  //
  // When fast and normal at same pointer, the X is A * Y + (A + 1) * Z. <- let m - (2 *n) == A
  // If a Start from head move X times and Normal also continue move X times, Start will
  // runt to "Found" pointer and Normal will run A loop (Y + Z) + Z so it will also at
  // Found pointer.
  // Therefore, this method can work.
  //
  //             Found  Same
  //   Start  X    |  Y  |  Z
  //    |----------*-----*----|
  //               |          |
  //               |----------|
  //
  // Conclusion: Finally, I find this method is very useful and we can use it to detect cycle
  //             in all of cases. (ex: 287_Find_the_Duplicate_Number.
  //
  Fast   = head;
  Normal = head;
  while (Fast != NULL && Fast->next != NULL) {
    Normal = Normal->next;
    Fast = Fast->next->next;
    if (Fast == Normal) {
      Start = head;
      while (Start != Normal) {
        Start = Start->next;
        Normal = Normal->next;
      }
      return Start;
    }
  }
  return NULL;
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
  struct ListNode   *Found;

  New1 = NewNode (3);
  New2 = NewNode (2);
  New3 = NewNode (0);
  New4 = NewNode (-4);

  New1->next = New2;
  New2->next = New3;
  New3->next = New4;
  New4->next = New2;

  Found = detectCycle (New1);

  printf ("The list has cycle ? %s\n", Found != NULL ? "True" : "False");
  if (Found != NULL) {
    printf ("The value in the node to start cycle is %d\n", Found->val);
  }


  New1 = NewNode (1);
  New2 = NewNode (2);

  New1->next = New2;
  New2->next = New1;
  Found = detectCycle (New1);
  printf ("The list has cycle ? %s\n", Found != NULL ? "True" : "False");
  if (Found != NULL) {
    printf ("The value in the node to start cycle is %d\n", Found->val);
  }

  New1 = NewNode (1);
  New1->next = NULL;
  Found = detectCycle (New1);
  printf ("The list has cycle ? %s\n", Found != NULL ? "True" : "False");
  if (Found != NULL) {
    printf ("The value in the node to start cycle is %d\n", Found->val);
  }

  New1 = NewNode (1);
  New2 = NewNode (2);
  New3 = NewNode (3);
  New1->next = New2;
  New2->next = New3;
  New3->next = New2;
  Found = detectCycle (New1);
  printf ("The list has cycle ? %s\n", Found != NULL ? "True" : "False");
  if (Found != NULL) {
    printf ("The value in the node to start cycle is %d\n", Found->val);
  }

  New1->next = New2;
  New2->next = NULL;
  Found = detectCycle (New1);
  printf ("The list has cycle ? %s\n", Found != NULL ? "True" : "False");
  if (Found != NULL) {
    printf ("The value in the node to start cycle is %d\n", Found->val);
  }
  return 0;
}