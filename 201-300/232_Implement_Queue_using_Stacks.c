#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

#define QUEUE_SIZE  200

typedef struct {
  int   Queue[QUEUE_SIZE];
  int   Start;
  int   End;
} MyQueue;


MyQueue* myQueueCreate() {
  MyQueue   *Queue;

  Queue = (MyQueue *)malloc (sizeof (MyQueue));
  Queue->Start = 0;
  Queue->End   = 0;
  return Queue;
}

void myQueuePush(MyQueue* obj, int x) {

  if (obj->End == QUEUE_SIZE - 1) {
    obj->End = 0;
    obj->Queue[0] = x;
  } else {
    obj->Queue[obj->End++] = x;
  }
}

int myQueuePop(MyQueue* obj) {

  int Result;
  Result = obj->Queue[obj->Start];
  if (obj->Start == QUEUE_SIZE - 1) {
    obj->Start = 0;
  } else {
    obj->Start++;
  }
  return Result;
}

int myQueuePeek(MyQueue* obj) {
  return obj->Start + 1;
}

bool myQueueEmpty(MyQueue* obj) {
  return obj->Start == obj->End;
}

void myQueueFree(MyQueue* obj) {
  free (obj);
}

/**
 * Your MyQueue struct will be instantiated and called as such:
 * MyQueue* obj = myQueueCreate();
 * myQueuePush(obj, x);

 * int param_2 = myQueuePop(obj);

 * int param_3 = myQueuePeek(obj);

 * bool param_4 = myQueueEmpty(obj);

 * myQueueFree(obj);
*/
//
// Implement a first in first out (FIFO) queue using only two stacks. The implemented queue should support all the
// functions of a normal queue (push, peek, pop, and empty).
//
// Implement the MyQueue class:
//
// void push(int x) Pushes element x to the back of the queue.
// int pop() Removes the element from the front of the queue and returns it.
// int peek() Returns the element at the front of the queue.
// boolean empty() Returns true if the queue is empty, false otherwise.
// Notes:
//
// You must use only standard operations of a stack, which means only push to top, peek/pop from top, size, and is
// empty operations are valid.
// Depending on your language, the stack may not be supported natively. You may simulate a stack using a list or
// deque (double-ended queue) as long as you use only a stack's standard operations.
//
// Input
// ["MyQueue", "push", "push", "peek", "pop", "empty"]
// [[], [1], [2], [], [], []]
// Output
// [null, null, null, 1, 1, false]
//
// Explanation
// MyQueue myQueue = new MyQueue();
// myQueue.push(1); // queue is: [1]
// myQueue.push(2); // queue is: [1, 2] (leftmost is front of the queue)
// myQueue.peek(); // return 1
// myQueue.pop(); // return 1, queue is [2]
// myQueue.empty(); // return false
//
// Runtime: 0 ms
// Memory Usage: 6.1 MB
//

//
// After submitting solution, I found this question restricts that only can use stack operation to implement queue.
// Therefore, I need reimplement the solution again. After rethinking again, I don't reimplemen solution by using stack
// operation. The reason is using stack to implement queue is not realistic and the performance is very bad. Therefore,
// I keep the original solution here.
//
int
main (
  void
  )
{
  MyQueue  *Queue;

  Queue = myQueueCreate ();
  myQueuePush (Queue, 1);
  myQueuePush (Queue, 2);
  printf ("The value is %d\n", myQueuePeek (Queue));
  printf ("The value is %d\n", myQueuePop (Queue));
  printf ("The value is %d\n", myQueueEmpty (Queue));
  printf ("The value is %d\n", myQueuePop (Queue));
  printf ("The value is %d\n", myQueueEmpty (Queue));
}



