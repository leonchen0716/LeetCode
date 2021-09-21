#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

typedef struct {
  int Min;
  int MinCount;
  int Tail;
  int *Stack;
} MinStack;

void UpdateMin (MinStack* obj) {

  int  Index;
  int  Min;
  int  Count;

  Min = obj->Stack[obj->Tail - 1];
  Count = 1;
  for (Index = obj->Tail - 2; Index >= 0; Index--) {
    if (Min > obj->Stack[Index]) {
      Min = obj->Stack[Index];
      Count = 1;
    }
    if (Min == obj->Stack[Index]) {
      Count++;
    }
  }
  obj->MinCount = Count;
  obj->Min      = Min;
}

/** initialize your data structure here. */

MinStack* minStackCreate() {
  MinStack  *Stack;

  Stack = (MinStack *)calloc (1, sizeof (MinStack));
  Stack->Stack = malloc (0x30000 * sizeof (int));
  return Stack;
}

void minStackPush(MinStack* obj, int val) {
  obj->Stack[obj->Tail++] = val;
  if (obj->MinCount == 0) {
    UpdateMin (obj);
  } else {
    if (obj->Min == val) {
      obj->MinCount++;
    }
    if (obj->Min > val) {
      obj->MinCount = 1;
      obj->Min = val;
    }
  }
}

void minStackPop(MinStack* obj) {

  obj->Tail--;
  if (obj->Stack[obj->Tail] == obj->Min) {
    obj->MinCount--;
    if (obj->MinCount == 0 && obj->Tail != 0) {
      UpdateMin (obj);
    }
  }
}

int minStackTop(MinStack* obj) {
  return obj->Stack[obj->Tail - 1];
}

int minStackGetMin(MinStack* obj) {
  return obj->Min;
}

void minStackFree(MinStack* obj) {
  free (obj->Stack);
  free (obj);
}


int
main (
  void
)
{
  MinStack   *minStack;
  int        Min;
  int        Val;

  minStack = minStackCreate();
  minStackPush (minStack, -2);
  minStackPush (minStack, 0);
  minStackPush (minStack, -3);
  Min = minStackGetMin (minStack);
  printf ("The Min is %d\n", Min);
  minStackPop (minStack);
  Val = minStackTop (minStack);
  printf ("The Val is %d\n", Val);
  Min = minStackGetMin (minStack);
  printf ("The Min is %d\n", Min);


//  minStack.push(-2);
//  minStack.push(0);
//  minStack.push(-3);
//  minStack.getMin(); // return -3
//  minStack.pop();
//  minStack.top();    // return 0
//  minStack.getMin(); // return -2
}