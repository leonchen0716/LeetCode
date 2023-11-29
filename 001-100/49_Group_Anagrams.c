#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "uthash.h"

#define false 0
#define true 1

#if 0
int cmp(const void *a, const void *b)
{
 return *(char *)a - *(char *)b;
}


//
// Not familiar with the hash table usage.
// 1. C doesn't proivde standard hash feature.
// 2. May use third party code or use C++ hash mechanism. <--- Need study.
//
/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
//
// Input: strs = ["eat","tea","tan","ate","nat","bat"]
// Output: [["bat"],["nat","tan"],["ate","eat","tea"]]
//
char *** groupAnagrams(char ** strs, int strsSize, int* returnSize, int** returnColumnSizes){

  char  ***ReturnBuffer;
  char  **SortedStrs;
  char  **RecordStrs;
  int   Size;
  int   Index;
  int   IndexRecord;

  if (strsSize == 0) {
    return NULL;
  }

  //
  // Allocate memory for the usage.
  //
  SortedStrs = (char **)calloc (strsSize, sizeof (char *));
  RecordStrs = (char **)calloc (strsSize, sizeof (char *));
  ReturnBuffer = (char ***)calloc (strsSize, sizeof (char**));
  *returnColumnSizes = (int *)calloc (strsSize, sizeof (int));
  *returnSize = 0;
  //
  // Copy the strings to other buffer and sorted every string to ascending string.
  //
  for (Index = 0; Index < strsSize; Index++) {
    Size = strlen (strs[Index]) + 1;
    SortedStrs[Index] = malloc (Size);
    memcpy (SortedStrs[Index], strs[Index], Size);
    qsort(SortedStrs[Index], Size - 1, sizeof(char), cmp);
  }

  for (Index = 0; Index < strsSize; Index++) {
    for (IndexRecord = 0; IndexRecord < *returnSize; IndexRecord++) {
       //
       // If the group exists, append the str to the end of this group.
       //
       if (strcmp (SortedStrs[Index], RecordStrs[IndexRecord]) == 0) {
         (*returnColumnSizes)[IndexRecord]++;
         ReturnBuffer[IndexRecord] = (char **)realloc (ReturnBuffer[IndexRecord], (*returnColumnSizes)[IndexRecord] * sizeof (char *));
         ReturnBuffer[IndexRecord][(*returnColumnSizes)[IndexRecord] - 1] = strs[Index];
         break;
       }
    }
    //
    // No group for this string, create a new group and add this string to this group.
    //
    if (IndexRecord == *returnSize) {
      (*returnColumnSizes)[IndexRecord] = 1;
      ReturnBuffer[IndexRecord] = (char **)malloc (sizeof (char *));
      ReturnBuffer[IndexRecord][0] = strs[Index];
      RecordStrs[*returnSize] = SortedStrs[Index];
      (*returnSize)++;
    }
  }
  //
  // Free resource before return.
  //
  for (Index = 0; Index < strsSize; Index++) {
    free (SortedStrs[Index]);
  }
  free (SortedStrs);
  free (RecordStrs);
  return ReturnBuffer;
}
#endif
#if 1

typedef struct {
  char           Key[26];
  int            ListSize;
  char           **List;
  UT_hash_handle hh;
} HASH_DATA;

HASH_DATA    *t;


void
CreateStrMap (char *Str, char * Map) {
  int   Index;
  memset (Map, 0, 26);
  while (*Str != '\0') {
    Map[*Str - 'a']++;
    Str++;
  }
}

//
// Not familiar with the hash table usage.
// 1. C doesn't proivde standard hash feature.
// 2. May use third party code or use C++ hash mechanism. <--- Need study.
//
/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
//
// Input: strs = ["eat","tea","tan","ate","nat","bat"]
// Output: [["bat"],["nat","tan"],["ate","eat","tea"]]
//
// Runtime
// Details
// 34ms
// Beats 97.88%of users with C
// Memory
// Details
// 15.27MB
// Beats 75.66%of users with C
//
char *** groupAnagrams(char ** strs, int strsSize, int* returnSize, int** returnColumnSizes){
  int         Index;
  char        Map[26];
  HASH_DATA   *Element;
  HASH_DATA   *Temp;
  int         Count;
  char        ***Ret;

  if (strsSize == 0) {
    return NULL;
  }
  t = NULL;

  for (Index = 0; Index < strsSize; Index++) {
     CreateStrMap (strs[Index], Map);
     HASH_FIND(hh, t, Map, 26, Element);
     if (Element == NULL) {
       Element = malloc (sizeof(HASH_DATA));
       memcpy (Element->Key, Map, 26);
       Element->ListSize = 1;
       Element->List = malloc(sizeof(char *));
       Element->List[0] = strs[Index];
       HASH_ADD (hh, t, Key, 26, Element);
     } else {
       Element->ListSize++;
       Element->List = realloc(Element->List, sizeof(char *) * (Element->ListSize));
       Element->List[Element->ListSize - 1] = strs[Index];
     }
  }
  *returnSize = HASH_COUNT (t);
   Ret = malloc (*returnSize * sizeof(char **));
   *returnColumnSizes = malloc (*returnSize * sizeof(int));
   Count = 0;
   HASH_ITER (hh, t, Element, Temp){
     (*returnColumnSizes)[Count] = Element->ListSize;
     Ret[Count++]                = Element->List;
   }
   HASH_ITER(hh, t, Element, Temp){
     free(Element);
   }
   return Ret;
}
#endif
//
// Copy from leetcode and this code use hash table. The performance is better than
// sort character in string and compare them
// TODO: Need study this code
//
///**
// * Return an array of arrays of size *returnSize.
// * The sizes of the arrays are returned as *returnColumnSizes array.
// * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
// */
//typedef struct{
//    unsigned char key[26];
//    int listSize;
//    char **list;
//    UT_hash_handle hh;
//} Map;
//
//void create_freq_map(char *strs,unsigned char *fm){
//    for(int i=0;strs[i]!='\0';i++){
//        fm[strs[i]-'a']++;
//    }
//}
//
//char *** groupAnagrams(char ** strs, int strsSize, int* returnSize, int** returnColumnSizes){
//    Map *map=NULL,*elem=NULL,*tmp=NULL;
//    unsigned char freqMap[26];
//    char ***ret=NULL;
//    int mapId=0;
//    if(strsSize<=0){
//        return NULL;
//    }
//    for(int i=0;i<strsSize;i++){
//        memset(freqMap,'0',sizeof(freqMap));
//        create_freq_map(strs[i],freqMap);
//        HASH_FIND(hh,map,freqMap,26,elem);
//        if(!elem){
//            elem=malloc(sizeof(Map));
//            memcpy(elem->key,freqMap,26);
//            elem->listSize=1;
//            elem->list=malloc(sizeof(char **));
//            elem->list[0]=strs[i];
//            HASH_ADD(hh,map,key,26,elem);
//        }
//        else{
//            elem->listSize++;
//            elem->list=realloc(elem->list,
//                               elem->listSize*sizeof(char **));
//            elem->list[elem->listSize-1]=strs[i];
//        }
//    }
//    *returnSize=HASH_COUNT(map);
//    ret=malloc(*returnSize *sizeof(char **));
//    *returnColumnSizes=malloc(*returnSize*sizeof(int));
//    HASH_ITER(hh,map,elem,tmp){
//        (*returnColumnSizes)[mapId]=elem->listSize;
//        ret[mapId++]=elem->list;
//    }
//    HASH_ITER(hh,map,elem,tmp){
//        free(elem);
//    }
//    return ret;
//}

main (
  void
  )
{

  int  Index;
  int  Col;
  char *Strs[] = {"eat","tea","tan","ate","nat","bat"};
  char *Strs2[] = {""};
  char *Strs3[] = {"a"};
  int  StrCount;
  int  ReturnSize;
  int  *ReturnColumnSizes;
  char ***ReturnBuffer;

  StrCount = sizeof (Strs) / sizeof (char *);

  printf ("The Sngs are:\n");
  for (Index = 0; Index < StrCount; Index++) {
    printf ("  %s", Strs[Index]);
  }
  printf ("\n");

  ReturnSize = 0;
  ReturnBuffer = groupAnagrams (Strs, StrCount, &ReturnSize, &ReturnColumnSizes);

  printf ("The return size is %d:\n", ReturnSize);
  for (Index = 0; Index < ReturnSize; Index++) {
    for (Col = 0; Col < ReturnColumnSizes[Index]; Col++) {
      printf ("  %s", ReturnBuffer[Index][Col]);
    }
    printf ("\n");
  }

  StrCount = sizeof (Strs2) / sizeof (char *);
  ReturnSize = 0;
  ReturnBuffer = groupAnagrams (Strs2, StrCount, &ReturnSize, &ReturnColumnSizes);

  printf ("The return size is %d:\n", ReturnSize);
  for (Index = 0; Index < ReturnSize; Index++) {
    for (Col = 0; Col < ReturnColumnSizes[Index]; Col++) {
      printf ("  %s", ReturnBuffer[Index][Col]);
    }
    printf ("\n");
  }

  StrCount = sizeof (Strs3) / sizeof (char *);
  ReturnSize = 0;
  ReturnBuffer = groupAnagrams (Strs3, StrCount, &ReturnSize, &ReturnColumnSizes);

  printf ("The return size is %d:\n", ReturnSize);
  for (Index = 0; Index < ReturnSize; Index++) {
    for (Col = 0; Col < ReturnColumnSizes[Index]; Col++) {
      printf ("  %s", ReturnBuffer[Index][Col]);
    }
    printf ("\n");
  }

}