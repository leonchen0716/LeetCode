#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

//
//  Need using TRIE to do this.
//  I considered to use TRIE before. But I think get all of the Prefix sum is a bit complex.
//  In fact, using recursion is easy to implement it.
//
//typedef struct _MAP_MEMBER MAP_MEMBER
//
//struct MAP_MEMBER {
//  char         Str[51];
//  int          Value;
//  MAP_MEMBER   *Next;
//};
//
//typedef struct {
//  MAP_MEMBER  *Record[1001];
//  MAP_MEMBER  Root;
//} MapSum;
//
//bool CompareStr (char *Src, char *Dest, int Len) {
//  int  Index;
//
//  for (Index = 0; Index < Len; Index++) {
//    if (Src[Index] != Dest[Index]) {
//      return Src[Index] - Dest[Index];
//    }
//  }
//  return 0;
//}
//
//
//MapSum* mapSumCreate() {
//  MapSum  *Map;
//
//  Map = calloc (1, sizeof (MapSum));
//  return Map;
//}
//
//void mapSumInsert(MapSum* obj, char * key, int val) {
//  int          Len;
//  MAP_MEMBER   *Prev;
//  MAP_MEMBER   *Cur;
//  MAP_MEMBER   *Node;
//  int          Result;
//
//  Len = strlen (key);
//  Prev = &obj->Root;
//  Cur = Prev->Next;
//  while (Cur != NULL) {
//    Result = CompareStr (Cur->Str, key, Len + 1);
//    if (Result == 0) {
//      Cur->Value = val;
//      return;
//    } else if (Result > 0) {
//      break;
//    }
//    Prev = Cur;
//    Cur = Cur->Next;
//  }
//  Node = malloc (sizeof MAP_MEMBER);
//  strcpy (Node->Str, key);
//  Node->Value = Val;
//  Node->Next = Cur;
//  Prev->Next = Node;
//
//}
//
//int mapSumSum(MapSum* obj, char * prefix) {
//  int Cur;
//  int Total;
//  int Len;
//
//  Cur = obj->Root.Next;
//  Len = strlen (prefix);
//  Total = 0;
//  while (Cur != NULL) {
//    Result = CompareStr (Cur->Str, prefix, Len);
//    if (Result == 0) {
//      Total += Cur->val;
//    } else if (Result > 0) {
//      break;
//    }
//  }
//  return Total;
//}
//
//void mapSumFree(MapSum* obj) {
//  MAP_MEMBER   *Cur;
//  MAP_MEMBER   *Next;
//
//  Cur = obj->Root.Next;
//  Next = NULL;
//  if (Cur != NULL) {
//    Next = Cur->Next;
//  }
//  while (Next != NULL) {
//    free (Cur);
//    Cur = Next;
//    Next = Next->Next;
//  }
//  free (Cur);
//  free (Obj);
//}


typedef struct MapSumNode {
	int               Val;
	struct MapSumNode *Node[26];
} MapSum;


MapSum* mapSumCreate()
{
  MapSum *Map;

	Map = calloc(1, sizeof(MapSum));
	return Map;
}

void mapSumInsert(MapSum* obj, char * key, int val)
{
	while (*key) {
		if (obj->Node[*key - 'a'] == NULL) {
			obj->Node[*key - 'a'] = mapSumCreate ();
		}
		obj = obj->Node[*key - 'a'];
		key++;
	}
	obj->Val = val;
}

int CalculateChildSum(MapSum *Head)
{
	int Result;
	int Index;

	Result = Head->Val;
	for (Index = 0; Index < 26; Index++) {
		if (Head->Node[Index] != NULL) {
			Result += CalculateChildSum (Head->Node[Index]);
		}
	}
	return Result;
}

int mapSumSum(MapSum* obj, char * prefix)
{
	while (*prefix) {
		if (obj == NULL) {
			break;
		}
		obj = obj->Node[*prefix - 'a'];
		prefix++;
	}
	return obj == NULL ? 0 : CalculateChildSum (obj);
}

void mapSumFree(MapSum* obj)
{
  int  Index;
	if (obj == NULL) {
		return;
	}

	for (Index = 0; Index < 26; Index++) {
		mapSumFree(obj->Node[Index]);
	}
	free(obj);
}


//
// Design a map that allows you to do the following:
//
// Maps a string key to a given value.
// Returns the sum of the values that have a key with a prefix equal to a given string.
// Implement the MapSum class:
//
// MapSum() Initializes the MapSum object.
// void insert(String key, int val) Inserts the key-val pair into the map. If the key already
// existed, the original key-value pair will be overridden to the new one.
// int sum(string prefix) Returns the sum of all the pairs' value whose key starts with the prefix.
//
/**
 * Your MapSum struct will be instantiated and called as such:
 * MapSum* obj = mapSumCreate();
 * mapSumInsert(obj, key, val);

 * int param_2 = mapSumSum(obj, prefix);

 * mapSumFree(obj);
*/
//
//Runtime: 12 ms
//Memory Usage: 6.7 MB
//
// Example 1:
//
// Input
// ["MapSum", "insert", "sum", "insert", "sum"]
// [[], ["apple", 3], ["ap"], ["app", 2], ["ap"]]
// Output
// [null, null, 3, null, 5]
//
// Explanation
// MapSum mapSum = new MapSum();
// mapSum.insert("apple", 3);
// mapSum.sum("ap");           // return 3 (apple = 3)
// mapSum.insert("app", 2);
// mapSum.sum("ap");           // return 5 (apple + app = 3 + 2 = 5)
//
void
main (
  void
  )
{
  MapSum  *Map;
  Map = mapSumCreate ();
  mapSumInsert (Map, "apple", 3);
  printf ("Map sum is %d\n", mapSumSum (Map, "ap"));
  mapSumInsert (Map, "app", 2);
  printf ("Map sum is %d\n", mapSumSum (Map, "ap"));

}
