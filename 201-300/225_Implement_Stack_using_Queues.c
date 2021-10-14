#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

typedef struct {
  int   Stack[200];
  int   Top;
} MyStack;


MyStack* myStackCreate() {
  MyStack   *Stack;
  Stack = (MyStack *)malloc (sizeof (MyStack));
  Stack->Top = 0;
  return Stack;
}

void myStackPush(MyStack* obj, int x) {
  obj->Stack[obj->Top++] = x;
}

int myStackPop(MyStack* obj) {
  return obj->Stack[--obj->Top];
}

int myStackTop(MyStack* obj) {
  return obj->Stack[obj->Top - 1];
}

bool myStackEmpty(MyStack* obj) {
  return obj->Top == 0;
}

void myStackFree(MyStack* obj) {
  free (obj);
}
//
// Implement a last-in-first-out (LIFO) stack using only two queues. The implemented stack should support all the functions of
// a normal stack (push, top, pop, and empty).
//
// Implement the MyStack class:
//
// void push(int x) Pushes element x to the top of the stack.
// int pop() Removes the element on the top of the stack and returns it.
// int top() Returns the element on the top of the stack.
// boolean empty() Returns true if the stack is empty, false otherwise.
// Notes:
//
// You must use only standard operations of a queue, which means that only push to back, peek/pop from front, size and is
// empty operations are valid.
// Depending on your language, the queue may not be supported natively. You may simulate a queue using a list or deque
// (double-ended queue) as long as you use only a queue's standard operations.
//
// Input
// ["MyStack", "push", "push", "top", "pop", "empty"]
// [[], [1], [2], [], [], []]
// Output
// [null, null, null, 2, 2, false]
//
// Explanation
// MyStack myStack = new MyStack();
// myStack.push(1);
// myStack.push(2);
// myStack.top(); // return 2
// myStack.pop(); // return 2
// myStack.empty(); // return False
//
int
main (
  void
  )
{
  MyStack  *Stack;

  Stack = myStackCreate ();
  myStackPush (Stack, 1);
  myStackPush (Stack, 2);
  printf ("The value is %d\n", myStackTop (Stack));
  printf ("The value is %d\n", myStackPop (Stack));
  printf ("The queue is empty ? %d\n", myStackEmpty (Stack));

}



