#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

typedef struct _LIST_ENTRY LIST_ENTRY;

struct _LIST_ENTRY {
  LIST_ENTRY  *ForwardLink;
  LIST_ENTRY  *BackLink;
  int         Value;
};

typedef struct {
  int          MaxCnt;
  int          Cnt;
  LIST_ENTRY   Entry;
} MyCircularQueue;



MyCircularQueue* myCircularQueueCreate(int k) {
  MyCircularQueue   *MyQueue;

  MyQueue = malloc (sizeof (MyCircularQueue));
  MyQueue->MaxCnt = k;
  MyQueue->Cnt    = 0;
  MyQueue->Entry.ForwardLink = &MyQueue->Entry;
  MyQueue->Entry.BackLink    = &MyQueue->Entry;

  return MyQueue;
}

bool myCircularQueueEnQueue(MyCircularQueue* obj, int value) {
  LIST_ENTRY     *Entry;
  LIST_ENTRY     *ListHead;

  if (obj->MaxCnt == obj->Cnt) {
    return false;
  }
  Entry = malloc (sizeof (LIST_ENTRY));
  Entry->Value = value;
  ListHead = &obj->Entry;

  Entry->ForwardLink = ListHead;
  Entry->BackLink = ListHead->BackLink;
  Entry->BackLink->ForwardLink = Entry;
  ListHead->BackLink = Entry;

  obj->Cnt++;

  return true;

}

bool myCircularQueueDeQueue(MyCircularQueue* obj) {

  LIST_ENTRY     *Entry;
  if (obj->Cnt == 0) {
    return false;
  }

  Entry = obj->Entry.ForwardLink;

  Entry->ForwardLink->BackLink = Entry->BackLink;
  Entry->BackLink->ForwardLink = Entry->ForwardLink;

  free (Entry);
  obj->Cnt--;
  return true;
}

int myCircularQueueFront(MyCircularQueue* obj) {
  if (obj->Cnt == 0) {
    return -1;
  }
  return obj->Entry.ForwardLink->Value;
}

int myCircularQueueRear(MyCircularQueue* obj) {
  if (obj->Cnt == 0) {
    return -1;
  }
//  printf ("Value is %d %d\n", obj->Entry.BackLink->Value, obj->Entry.BackLink->BackLink->Value);
  return obj->Entry.BackLink->Value;
}

bool myCircularQueueIsEmpty(MyCircularQueue* obj) {
  return obj->Cnt == 0;
}

bool myCircularQueueIsFull(MyCircularQueue* obj) {
  return obj->Cnt == obj->MaxCnt;
}

void myCircularQueueFree(MyCircularQueue* obj) {
  LIST_ENTRY     *Entry;

  while (obj->Cnt != 0) {
    Entry = obj->Entry.ForwardLink;
    Entry->ForwardLink->BackLink = Entry->BackLink;
    Entry->BackLink->ForwardLink = Entry->ForwardLink;
    free (Entry);
    obj->Cnt--;
  }
  free (obj);
}
//
//Design your implementation of the circular queue. The circular queue is a linear data
//structure in which the operations are performed based on FIFO (First In First Out)
//principle and the last position is connected back to the first position to make a circle.
//It is also called "Ring Buffer".
//
//One of the benefits of the circular queue is that we can make use of the spaces in front
//of the queue. In a normal queue, once the queue becomes full, we cannot insert the next
//element even if there is a space in front of the queue. But using the circular queue,
//  we can use the space to store new values.
//
//Implementation the MyCircularQueue class:
//
//MyCircularQueue(k) Initializes the object with the size of the queue to be k.
//int Front() Gets the front item from the queue. If the queue is empty, return -1.
//int Rear() Gets the last item from the queue. If the queue is empty, return -1.
//boolean enQueue(int value) Inserts an element into the circular queue. Return true if the operation is successful.
//boolean deQueue() Deletes an element from the circular queue. Return true if the operation is successful.
//boolean isEmpty() Checks whether the circular queue is empty or not.
//boolean isFull() Checks whether the circular queue is full or not.
//You must solve the problem without using the built-in queue data structure in your programming language.
//
//
//Example 1:
//
//Input
//["MyCircularQueue", "enQueue", "enQueue", "enQueue", "enQueue", "Rear", "isFull", "deQueue", "enQueue", "Rear"]
//[[3], [1], [2], [3], [4], [], [], [], [4], []]
//Output
//[null, true, true, true, false, 3, true, true, true, 4]
//
//Explanation
//MyCircularQueue myCircularQueue = new MyCircularQueue(3);
//myCircularQueue.enQueue(1); // return True
//myCircularQueue.enQueue(2); // return True
//myCircularQueue.enQueue(3); // return True
//myCircularQueue.enQueue(4); // return False
//myCircularQueue.Rear();     // return 3
//myCircularQueue.isFull();   // return True
//myCircularQueue.deQueue();  // return True
//myCircularQueue.enQueue(4); // return True
//myCircularQueue.Rear();     // return 4

void
main (
  void
  )
{
  MyCircularQueue   *Queue;

  Queue = myCircularQueueCreate (3);
  printf ("myCircularQueueEnQueue is %d\n", myCircularQueueEnQueue (Queue, 1));
  printf ("myCircularQueueEnQueue is %d\n", myCircularQueueEnQueue (Queue, 2));
  printf ("myCircularQueueEnQueue is %d\n", myCircularQueueEnQueue (Queue, 3));
  printf ("myCircularQueueEnQueue is %d\n", myCircularQueueEnQueue (Queue, 4));
  printf ("myCircularQueueRear is %d\n",    myCircularQueueRear (Queue));
  printf ("myCircularQueueFront is %d\n",    myCircularQueueFront (Queue));
  printf ("myCircularQueueIsFull is %d\n", myCircularQueueIsFull (Queue));
  printf ("myCircularQueueIsFull is %d\n", myCircularQueueDeQueue (Queue));
  printf ("myCircularQueueEnQueue is %d\n", myCircularQueueEnQueue (Queue, 4));
  printf ("myCircularQueueRear is %d\n",    myCircularQueueRear (Queue));

  myCircularQueueFree (Queue);
}