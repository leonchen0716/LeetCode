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

typedef struct list  LIST;

struct list {
  LIST  *Next;
  int   Key;
  int   Value;
};

typedef struct {
  LIST   **MyData;
  int   Size;
} MyHashMap;



MyHashMap* myHashMapCreate() {
  MyHashMap   *Obj;
  int         Index;

  Obj = malloc (sizeof (MyHashMap));
  Obj->Size = 1999;
  Obj->MyData = calloc (Obj->Size, sizeof (LIST *));
  return Obj;
}

void myHashMapPut(MyHashMap* obj, int key, int value) {
  int  Index;
  LIST *List;

  Index = key % obj->Size;

  List = obj->MyData[Index];
  while (List != NULL) {
    if (List->Key == key) {
      List->Value = value;
      return;
    }
    List = List->Next;
  }
  List = malloc (sizeof (LIST));
  List->Key   = key;
  List->Value = value;
  List->Next = obj->MyData[Index];
  obj->MyData[Index] = List;
}

int myHashMapGet(MyHashMap* obj, int key) {
  int  Index;
  LIST *List;


  Index = key % obj->Size;
  List = obj->MyData[Index];
  while (List != NULL) {
    if (List->Key == key) {
      return List->Value;
    }
    List = List->Next;
  }
  return -1;
}

void myHashMapRemove(MyHashMap* obj, int key) {
  int  Index;
  LIST *List;
  LIST *Prev;

  Index = key % obj->Size;
  if (obj->MyData[Index] == NULL) {
    return;
  }
  List = obj->MyData[Index];
  Prev  = List;
  if (List->Key == key) {
    obj->MyData[Index] = List->Next;
    free (List);
    return;
  }
  List = List->Next;

  while (List != NULL) {
    if (List->Key == key) {
      Prev->Next = List->Next;
      free (List);
      return;
    }
    Prev = List;
    List = List->Next;
  }
}

void myHashMapFree(MyHashMap* obj) {

}
//
// Runtime: 131 ms
// Memory Usage: 31.8 MB
//
//
// Example 1:
//
// Input
// ["MyHashMap", "put", "put", "get", "get", "put", "get", "remove", "get"]
// [[], [1, 1], [2, 2], [1], [3], [2, 1], [2], [2], [2]]
// Output
// [null, null, null, 1, -1, null, 1, null, -1]
//
// Explanation
// MyHashMap myHashMap = new MyHashMap();
// myHashMap.put(1, 1); // The map is now [[1,1]]
// myHashMap.put(2, 2); // The map is now [[1,1], [2,2]]
// myHashMap.get(1);    // return 1, The map is now [[1,1], [2,2]]
// myHashMap.get(3);    // return -1 (i.e., not found), The map is now [[1,1], [2,2]]
// myHashMap.put(2, 1); // The map is now [[1,1], [2,1]] (i.e., update the existing value)
// myHashMap.get(2);    // return 1, The map is now [[1,1], [2,1]]
// myHashMap.remove(2); // remove the mapping for 2, The map is now [[1,1]]
// myHashMap.get(2);    // return -1 (i.e., not found), The map is now [[1,1]]
//
void
main (
  void
  )
{
  MyHashMap   *Obj;

  Obj = myHashMapCreate ();
  myHashMapPut (Obj, 1, 1);
  myHashMapPut (Obj, 2, 2);
  printf ("myHashMapGet is %d\n", myHashMapGet (Obj, 1));
  printf ("myHashMapGet is %d\n", myHashMapGet (Obj, 3));
  printf ("myHashMapGet is %d\n", myHashMapGet (Obj, 2));
  myHashMapPut (Obj, 2, 1);
  printf ("myHashMapGet is %d\n", myHashMapGet (Obj, 2));
  myHashMapRemove (Obj, 2);
  printf ("myHashMapGet is %d\n", myHashMapGet (Obj, 2));
}

