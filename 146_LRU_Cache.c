#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
//
//#define  FIRST_KEY    0xEEEEEE
//#define  FIRST_VALUE  0xEEEEEE
//
//#define  FREE_KEY    9999999
//#define  FREE_VALUE  9999999
//
//typedef struct _LIST_ENTRY LIST_ENTRY;
//
/////
///// _LIST_ENTRY structure definition.
/////
//struct _LIST_ENTRY {
//  LIST_ENTRY  *ForwardLink;
//  LIST_ENTRY  *BackLink;
//};
//
//typedef struct {
//  int          Key;
//  int          Val;
//  LIST_ENTRY   List;
//} LRUCache;
//
//#define OFFSET_OF(TYPE, Field) ((unsigned int) &(((TYPE *)0)->Field))
//#define BASE_CR(Record, TYPE, Field)  ((TYPE *) ((char *) (Record) - OFFSET_OF (TYPE, Field)))
//#define CACHE_FROM_LINK(a) BASE_CR (a, LRUCache, List)
//
//
//LIST_ENTRY *
//InsertHeadList (
//  LIST_ENTRY                *ListHead,
//  LIST_ENTRY                *Entry
//  )
//{
//
//  Entry->ForwardLink = ListHead->ForwardLink;
//  Entry->BackLink = ListHead;
//  Entry->ForwardLink->BackLink = Entry;
//  ListHead->ForwardLink = Entry;
//  return ListHead;
//}
//
//LIST_ENTRY *
//RemoveEntryList (
//  LIST_ENTRY          *Entry
//  )
//{
//  Entry->ForwardLink->BackLink = Entry->BackLink;
//  Entry->BackLink->ForwardLink = Entry->ForwardLink;
//  return Entry->ForwardLink;
//}
//
//
//LIST_ENTRY *
//GetFirstNode (
//  LIST_ENTRY          *List
//  )
//{
//  return List->ForwardLink;
//}
//
//LIST_ENTRY *
//GetPreviousNode (
//  LIST_ENTRY          *List
//  )
//{
//
//  return List->BackLink;
//}
//
//bool
//IsListEmpty (
//  LIST_ENTRY          *ListHead
//  )
//{
//  return (bool)(ListHead->ForwardLink == ListHead);
//}
//
//PrintLinkList (LRUCache *Obj) {
//  LRUCache      *CacheNode;
//  LIST_ENTRY    *Head;
//  LIST_ENTRY    *Node;
//
//  Head = &Obj->List;
//  for (Node = Head->ForwardLink; Node != Head; Node = Node->ForwardLink) {
//    CacheNode = CACHE_FROM_LINK (Node);
//    printf ("The CacheNode has key %d and value %d\n", CacheNode->Key, CacheNode->Val);
//  }
//}
//
//LRUCache* CreateLRUNode (int Key, int Value) {
//  LRUCache   *Node;
//
//  Node = (LRUCache *)malloc (sizeof (LRUCache));
//  Node->Key = Key;
//  Node->Val = Value;
//  Node->List.ForwardLink = &Node->List;
//  Node->List.BackLink     = &Node->List;
//
//  return Node;
//}
//
//
//// 1 <= capacity <= 3000
//// 0 <= key <= 104
//// 0 <= value <= 105
//// At most 2 * 105 calls will be made to get and put.
//
//LRUCache* lRUCacheCreate(int capacity) {
//  int        Index;
//  LRUCache   *Node;
//  LRUCache   *CacheHead;
//  LIST_ENTRY *Head;
//
//  CacheHead = CreateLRUNode (FIRST_KEY, FIRST_VALUE);
//  Head = &CacheHead->List;
//  for (Index = 0; Index < capacity; Index++) {
//    Node = CreateLRUNode (FREE_KEY, FREE_VALUE);
//    InsertHeadList (Head, &Node->List);
//  }
//  return CacheHead;
//}
//
//int lRUCacheGet(LRUCache* obj, int key) {
//  LIST_ENTRY   *Head;
//  LIST_ENTRY   *Node;
//  LRUCache     *CacheNode;
//
//  Head = &obj->List;
//
//  for (Node = Head->ForwardLink; Node != Head; Node = Node->ForwardLink) {
//    CacheNode = CACHE_FROM_LINK (Node);
//    if (CacheNode->Key == key) {
//      RemoveEntryList (Node);
//      InsertHeadList (Head, Node);
//      return CacheNode->Val;
//    }
//  }
//  return -1;
//
//
//}
//
//void lRUCachePut(LRUCache* obj, int key, int value) {
//  LIST_ENTRY   *Head;
//  LIST_ENTRY   *Node;
//  LRUCache     *CacheNode;
//  int          Val;
//
//  Head = &obj->List;
//  Node = GetPreviousNode (Head);
//  if (Node == Head) {
//    return;
//  }
//  Val = lRUCacheGet (obj, key);
//  if (Val != -1) {
//    Node = GetFirstNode (Head);
//    CacheNode = CACHE_FROM_LINK (Node);
//    CacheNode->Key = key;
//    CacheNode->Val = value;
//  } else {
//    RemoveEntryList (Node);
//    CacheNode = CACHE_FROM_LINK (Node);
//    CacheNode->Key = key;
//    CacheNode->Val = value;
//    InsertHeadList (Head, Node);
//  }
//}
//
//void lRUCacheFree(LRUCache* obj) {
//  LIST_ENTRY                 *Head;
//  LIST_ENTRY                 *Link;
//  LRUCache                   *CacheNode;
//
//  Head = &obj->List;
//
//  while (!IsListEmpty (Head)) {
//    Link = GetFirstNode (Head);
//    RemoveEntryList (Link);
//    CacheNode = CACHE_FROM_LINK (Link);
//    free (CacheNode);
//  }
//}

#define MAX_KEY  10000

typedef struct _CACHE_ENTRY CACHE_ENTRY;
typedef struct _LRUCache    LRUCache;

struct _CACHE_ENTRY {
  int              Key;
  int              Val;
  CACHE_ENTRY      *Prev;
  CACHE_ENTRY      *Next;
};

struct _LRUCache {
  int              MaxSize;
  int              Size;
  CACHE_ENTRY      *Head;
  CACHE_ENTRY      *Tail;
  CACHE_ENTRY      *Map[MAX_KEY];
};



void AddNode (LRUCache *Obj, int Value, int Key){
  CACHE_ENTRY    *Entry;

	Obj->Size++;
  Entry = (CACHE_ENTRY *)malloc (sizeof(CACHE_ENTRY));
	Entry->Val  = Value;
	Entry->Key  = Key;
	Entry->Prev = Obj->Tail;
	Entry->Next = NULL;
	Obj->Tail->Next = Entry;
  Obj->Tail = Entry;
	Obj->Map[Key] = Entry;
	return;
}

// delete an element at specified position:

void DeleteNode (LRUCache *Obj, CACHE_ENTRY *Entry){
	Obj->Size--;

	Obj->Map[Entry->Key] = NULL;
	if (Entry != Obj->Tail) {
    Entry->Prev->Next = Entry->Next;
	  Entry->Next->Prev = Entry->Prev;
	} else {
		Obj->Tail = Entry->Prev;
		Obj->Tail->Next = NULL;
	}
	free (Entry);
	return;
}


// 1 <= capacity <= 3000
// 0 <= key <= 104
// 0 <= value <= 105
// At most 2 * 105 calls will be made to get and put.

LRUCache* lRUCacheCreate(int capacity) {
  LRUCache   *Obj;

  Obj = (LRUCache *)calloc (1, sizeof (LRUCache));
  Obj->Head =(CACHE_ENTRY *) calloc (1, sizeof (CACHE_ENTRY));
	Obj->Tail = Obj->Head;
	Obj->MaxSize = capacity;
	Obj->Size = 0;

  return Obj;
}


int lRUCacheGet(LRUCache* obj, int key) {
  int   Value;

  printf ("Try to get %d key...\n", key);
  if (obj->Map[key] == NULL) {
    printf ("NOT found\n");
    return -1;
  }
  printf ("found\n");
  Value = obj->Map[key]->Val;
  DeleteNode (obj, obj->Map[key]);
  AddNode (obj, Value, key);
  obj->Map[key]= obj->Tail;
  return Value;
}

void lRUCachePut(LRUCache* obj, int key, int value) {
  if (obj->Map[key] == NULL && obj->Size == obj->MaxSize) {
    DeleteNode (obj, obj->Head->Next);
  }

  if (obj->Map[key] != NULL) {
    DeleteNode(obj, obj->Map[key]);
  }
  AddNode(obj, value, key);
}

void lRUCacheFree(LRUCache* obj) {

  while(obj->Head->Next != NULL) {
    DeleteNode(obj, obj->Head->Next);
  }
  free (obj->Head);
  free (obj);
  return;
}
// Runtime: 604 ms
/**
 * Your LRUCache struct will be instantiated and called as such:
 * LRUCache* obj = lRUCacheCreate(capacity);
 * int param_1 = lRUCacheGet(obj, key);

 * lRUCachePut(obj, key, value);

 * lRUCacheFree(obj);
*/
//
// Time Limit Exceeded -- using double link list to store the cache.
// need try to use other method to store the data. Maybe it's the time
// to study hash table.
// Change to use array and it is Runtime: 604 ms
//

/**
 * Your LRUCache struct will be instantiated and called as such:
 * LRUCache* obj = lRUCacheCreate(capacity);
 * int param_1 = lRUCacheGet(obj, key);

 * lRUCachePut(obj, key, value);

 * lRUCacheFree(obj);
*/
//
// Time Limit Exceeded -- using double link list to store the cache.
// need try to use other method to store the data. Maybe it's the time
// to study hash table.
//
int
main (
  void
  )
{
  LRUCache    *CacheObj;

  CacheObj = lRUCacheCreate (2);
  lRUCachePut (CacheObj, 1, 1);
  lRUCachePut (CacheObj, 2, 2);
  printf ("Try to get key 1 and value is %d\n", lRUCacheGet (CacheObj, 1));
  lRUCachePut (CacheObj, 3, 3);
  printf ("Try to get key 2 and value is %d\n", lRUCacheGet (CacheObj, 2));
  lRUCachePut (CacheObj, 4, 4);
  printf ("Try to get key 1 and value is %d\n", lRUCacheGet (CacheObj, 1));
  printf ("Try to get key 3 and value is %d\n", lRUCacheGet (CacheObj, 3));
  printf ("Try to get key 4 and value is %d\n", lRUCacheGet (CacheObj, 4));
  lRUCacheFree (CacheObj);
  printf ("Try to get key 4 and value is %d\n", lRUCacheGet (CacheObj, 4));

  CacheObj = lRUCacheCreate (2);
  printf ("Try to get key 2 and value is %d\n", lRUCacheGet (CacheObj, 2));
  lRUCachePut (CacheObj, 2, 6);
  printf ("Try to get key 1 and value is %d\n", lRUCacheGet (CacheObj, 1));
  lRUCachePut (CacheObj, 1, 5);
  lRUCachePut (CacheObj, 1, 2);
  printf ("Try to get key 1 and value is %d\n", lRUCacheGet (CacheObj, 1));
  printf ("Try to get key 2 and value is %d\n", lRUCacheGet (CacheObj, 2));

  CacheObj = lRUCacheCreate (1);
  printf ("Try to get key 0 and value is %d\n", lRUCacheGet (CacheObj, 0));
}