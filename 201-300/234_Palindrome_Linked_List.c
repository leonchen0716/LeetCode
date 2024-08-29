#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

struct ListNode {
    int val;
    struct ListNode *next;
};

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

//
// Given the head of a singly linked list, return true if it is a palindrome.
//
// Input: head = [1,2,2,1]
// Output: true
//
// Input: head = [1,2]
// Output: false
//
// Runtime: 128 ms
// Memory Usage: 41.1 MB
//
bool isPalindrome(struct ListNode* head){
  struct ListNode *Fast;
  struct ListNode *Slow;
  struct ListNode* Node2;
  struct ListNode* Node1;

  if (head->next == NULL) {
    return true;
  }
  //
  // Restriction : Follow up: Could you do it in O(n) time and O(1) space?
  // Based on restriction, we cannot allocate memory and store the value in array to check it.
  // The idea is using fast and slow parsing to find the center pointer of list first.
  // And then we can reverse the remaining part and comparing every item in header part
  // and remaing part to dtermine is it a palindrome.
  //
  //
  Fast = head;
  Slow = head;
  while (Fast != NULL) {
    Fast = Fast->next;
    if (Fast == NULL) {
      break;
    }
    Slow = Slow->next;
    Fast = Fast->next;
  }
  Node2 = reverseList (Slow);
  Node1 = head;
  while (Node2 != NULL) {
    if (Node1->val != Node2->val) {
      return false;
    }
    Node1= Node1->next;
    Node2= Node2->next;
  }
  return true;
}
#endif

struct ListNode *RevertList (struct ListNode* head) {
  struct ListNode DummyHead;
  struct ListNode *Next;

  DummyHead.next = NULL;
  while (head != NULL) {
    Next =  DummyHead.next;
    DummyHead.next = head;
    head = head->next;
    DummyHead.next->next = Next;
  }
  return DummyHead.next;
}


//
// Given the head of a singly linked list, return true if it is a palindrome.
//
// Input: head = [1,2,2,1]
// Output: true
//
// Input: head = [1,2]
// Output: false
//
// Runtime: 128 ms
// Memory Usage: 41.1 MB
//
bool isPalindrome(struct ListNode* head){
  struct ListNode *Fast;
  struct ListNode *Slow;
  struct ListNode* Node2;
  struct ListNode* Node1;

  if (head->next == NULL) {
    return true;
  }
  //
  // Provide example for both odd and even number case.
  // Uisng 1 -> 3 -> 2 as an example
  // using fast, slow to parsing it, slow is 3 -> 2 and head is 1 -> 3 -> 2
  // after reversing slow, slow becomes 2 -> 3 and head also becomes to 1 -> 3
  //
  // Uisng 1 -> 2-> 3 -> 4 as an example
  // using fast, slow to parsing it, slow is 3 -> 4 and head is 1 -> 2 -> 3 -> 4
  // after reversing slow, slow becomes 4 -> 3 and head also becomes to 1 -> 2 ->3
  //

  Fast = head;
  Slow = head;
  while (Fast != NULL) {
    Fast = Fast->next;
    if (Fast == NULL) {
      break;
    }
    Slow = Slow->next;
    Fast = Fast->next;
  }

  Node2 = RevertList (Slow);
  Node1 = head;
  while (Node2 != NULL) {
    if (Node1->val != Node2->val) {
      return false;
    }
    Node1= Node1->next;
    Node2= Node2->next;
  }
  return true;
}


void
main (
  void
  )
{
  struct ListNode  *Head;

  Head = NewNode (1);
  InsertNode (Head, NewNode (2));
  InsertNode (Head, NewNode (2));
  InsertNode (Head, NewNode (1));

  printf ("Is palindrome ? %d\n", isPalindrome (Head));

  Head = NewNode (1);
  InsertNode (Head, NewNode (2));
  printf ("Is palindrome ? %d\n", isPalindrome (Head));

  Head = NewNode (1);
  InsertNode (Head, NewNode (3));
  InsertNode (Head, NewNode (1));

  printf ("Is palindrome ? %d\n", isPalindrome (Head));

}



