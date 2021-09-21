#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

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
//
// Given the heads of two singly linked-lists headA and headB, return the node at which the two lists intersect.
// If the two linked lists have no intersection at all, return null.
//
// For example, the following two linked lists begin to intersect at node c1:
//
//
// The test cases are generated such that there are no cycles anywhere in the entire linked structure.
//
// Note that the linked lists must retain their original structure after the function returns.
//
// Custom Judge:
//
// The inputs to the judge are given as follows (your program is not given these inputs):
//
// intersectVal - The value of the node where the intersection occurs. This is 0 if there is no intersected node.
// listA - The first linked list.
// listB - The second linked list.
// skipA - The number of nodes to skip ahead in listA (starting from the head) to get to the intersected node.
// skipB - The number of nodes to skip ahead in listB (starting from the head) to get to the intersected node.
// The judge will then create the linked structure based on these inputs and pass the two heads, headA and headB to
// your program. If you correctly return the intersected node, then your solution will be accepted.
//

struct ListNode *getIntersectionNode(struct ListNode *headA, struct ListNode *headB) {
#if 0
  int             DeepA;
  int             DeepB;
  int             Diff;
  struct ListNode *Node;
  struct ListNode *NodeLong;
  struct ListNode *NodeShort;
  //
  // Runtime: 32 ms
  //
  if (headA == NULL || headB == NULL) {
    return NULL;
  }
  //
  // calculate the length of two list first.
  //
  Node = headA;
  DeepA = 0;
  while (Node != NULL) {
    DeepA++;
    Node = Node->next;
  }
  Node = headB;
  DeepB = 0;
  while (Node != NULL) {
    DeepB++;
    Node = Node->next;
  }
  //
  // The intersection part must be in the last part so compare the last part.
  // if any node in list A and B are the same, then return the address of the Node.
  // Otherwise, it is not found and return NULL.
  //
  if (DeepA > DeepB) {
    NodeLong  = headA;
    NodeShort = headB;
    Diff = DeepA - DeepB;
  } else {
    NodeLong  = headB;
    NodeShort = headA;
    Diff = DeepB - DeepA;
  }
  while (Diff != 0) {
    NodeLong = NodeLong->next;
    Diff--;
  }

  while (NodeLong != NULL) {
    if (NodeLong == NodeShort) {
      return NodeLong;
    }
    NodeLong  = NodeLong->next;
    NodeShort = NodeShort->next;
  }

  return NULL;
#endif
  struct ListNode *ptr1, *ptr2;
  //
  // Runtime: 28 ms
  //
  //
  // Traversal two different list and one is from A and another is from B.
  // First one is A->B and second one is B->A.
  // If any address of the node is the same, then it is what we want to search.
  // Otherwise, return NULL.
  //
  ptr1 = headA;
  ptr2 = headB;
  while(ptr1 != ptr2){
    ptr1 = ptr1 ? ptr1->next : headB;
    ptr2 = ptr2 ? ptr2->next : headA;
  }
  return ptr1;

}


int
main (
  void
)
{
  struct ListNode Head1 = {4};
  struct ListNode Node11 = {1};
  struct ListNode Node12 = {8};
  struct ListNode Node13 = {4};
  struct ListNode Node14 = {5};
  struct ListNode Head2 = {5};
  struct ListNode Node21 = {6};
  struct ListNode Node22 = {1};
  struct ListNode *Node;

  struct ListNode Head3 = {1};
  struct ListNode Node31 = {9};
  struct ListNode Node32 = {1};
  struct ListNode Node33 = {2};
  struct ListNode Node34 = {4};
  struct ListNode Head4 = {3};

  struct ListNode Head5 = {2};
  struct ListNode Node51 = {4};
  struct ListNode Node52 = {6};
  struct ListNode Head6 = {1};
  struct ListNode Node61 = {5};


  InsertNode (&Head1, &Node11);
  InsertNode (&Head1, &Node12);
  InsertNode (&Head1, &Node13);
  InsertNode (&Head1, &Node14);
  InsertNode (&Head2, &Node21);
  InsertNode (&Head2, &Node22);

  Node22.next = &Node12;

  Node = getIntersectionNode (&Head1, &Head2);
  if (Node == NULL) {
    printf ("NOT FOUND\n");
  } else {
    printf ("The vlaue in the first intersection node is %d\n", Node->val);
  }


  InsertNode (&Head3, &Node31);
  InsertNode (&Head3, &Node32);
  InsertNode (&Head3, &Node33);
  InsertNode (&Head3, &Node34);
  Head4.next = &Node33;

  Node = getIntersectionNode (&Head3, &Head4);
  if (Node == NULL) {
    printf ("NOT FOUND\n");
  } else {
    printf ("The vlaue in the first intersection node is %d\n", Node->val);
  }

  InsertNode (&Head5, &Node51);
  InsertNode (&Head5, &Node52);
  InsertNode (&Head6, &Node61);

  Node = getIntersectionNode (&Head5, &Head6);
  if (Node == NULL) {
    printf ("NOT FOUND\n");
  } else {
    printf ("The vlaue in the first intersection node is %d\n", Node->val);
  }

  return 0;
}