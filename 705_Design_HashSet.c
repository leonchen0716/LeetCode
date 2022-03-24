#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <limits.h>
#include "uthash.h"

typedef struct {
  int   *MyData;
  int   Size;
} MyHashSet;


MyHashSet* myHashSetCreate() {
  MyHashSet   *Obj;
  int         Index;

  Obj = malloc (sizeof (MyHashSet));
  Obj->Size = 19999;
  Obj->MyData = malloc ((Obj->Size + 1) * sizeof (int));

  for (Index = 0; Index < Obj->Size; Index++) {
    Obj->MyData[Index] = -1;
  }
  return Obj;
}

void myHashSetAdd(MyHashSet* obj, int key) {
  int  Value;
  int  OrgValue;

  Value = key % obj->Size;
  OrgValue = Value;
  while (Value < obj->Size) {
    if (obj->MyData[Value] == key) {
      return;
    }
    if (obj->MyData[Value] == -1 || obj->MyData[Value] == -2) {
      obj->MyData[Value] = key;
      return;
    }
    Value++;
  }
  Value = 0;
  while (Value < OrgValue) {
    if (obj->MyData[Value] == key) {
      return;
    }
    if (obj->MyData[Value] == -1 || obj->MyData[Value] == -2) {
      obj->MyData[Value] = key;
      return;
    }
    Value++;
  }

}

void myHashSetRemove(MyHashSet* obj, int key) {
  int  Value;
  int  OrgValue;

  Value = key % obj->Size;
  OrgValue = Value;
  while (Value < obj->Size) {
    if (obj->MyData[Value] == key) {
      obj->MyData[Value] = -2;
      return;
    }
    if (obj->MyData[Value] == -1) {
      return;
    }
    Value++;
  }
  Value = 0;
  while (Value < OrgValue) {
    if (obj->MyData[Value] == key) {
      obj->MyData[Value] = -2;
      return;
    }
    if (obj->MyData[Value] == -1) {
      return;
    }
    Value++;
  }
}

bool myHashSetContains(MyHashSet* obj, int key) {
  int  Value;
  int  OrgValue;

  Value = key % obj->Size;
  OrgValue = Value;
  while (Value < obj->Size) {
    if (obj->MyData[Value] == key) {
      return true;
    }
    if (obj->MyData[Value] == -1) {
      return false;
    }
    Value++;
  }
  Value = 0;
  while (Value < OrgValue) {
    if (obj->MyData[Value] == key) {
      return true;
    }
    if (obj->MyData[Value] == -1) {
      return false;
    }
    Value++;
  }
  return false;
}

void myHashSetFree(MyHashSet* obj) {
  free (obj->MyData);
  free (obj);
}
//
// Runtime: 181 ms
// Memory Usage: 28.4 MB
//
//
// Example 1:
//
// Input
// ["MyHashSet", "add", "add", "contains", "contains", "add", "contains", "remove", "contains"]
// [[], [1], [2], [1], [3], [2], [2], [2], [2]]
// Output
// [null, null, null, true, false, null, true, null, false]
//
// Explanation
// MyHashSet myHashSet = new MyHashSet();
// myHashSet.add(1);      // set = [1]
// myHashSet.add(2);      // set = [1, 2]
// myHashSet.contains(1); // return True
// myHashSet.contains(3); // return False, (not found)
// myHashSet.add(2);      // set = [1, 2]
// myHashSet.contains(2); // return True
// myHashSet.remove(2);   // set = [1]
// myHashSet.contains(2); // return False, (already removed)
//
void
main (
  void
  )
{
  MyHashSet   *Obj;

  Obj = myHashSetCreate ();
  myHashSetAdd (Obj, 1);
  myHashSetAdd (Obj, 2);
  printf ("myHashSetContains is %s\n", myHashSetContains (Obj, 1) ? "True" : "False");
  printf ("myHashSetContains is %s\n", myHashSetContains (Obj, 3) ? "True" : "False");
  myHashSetAdd (Obj, 2);
  printf ("myHashSetContains is %s\n", myHashSetContains (Obj, 2) ? "True" : "False");
  myHashSetRemove (Obj, 2);
  printf ("myHashSetContains is %s\n", myHashSetContains (Obj, 2) ? "True" : "False");
  myHashSetAdd (Obj, 20002);
  myHashSetAdd (Obj, 19999);
  myHashSetAdd (Obj, 39999);
  printf ("myHashSetContains is %s\n", myHashSetContains (Obj, 3) ? "True" : "False");
  printf ("myHashSetContains is %s\n", myHashSetContains (Obj, 20003) ? "True" : "False");
  printf ("myHashSetContains is %s\n", myHashSetContains (Obj, 20002) ? "True" : "False");
  printf ("myHashSetContains is %s\n", myHashSetContains (Obj, 20001) ? "True" : "False");
  printf ("myHashSetContains is %s\n", myHashSetContains (Obj, 19999) ? "True" : "False");
  printf ("myHashSetContains is %s\n", myHashSetContains (Obj, 39999) ? "True" : "False");

}

