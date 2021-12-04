#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "uthash.h"

void
PrintStrings (char ** wordList, int wordListSize) {
  int   Index;

  printf ("\n");
  for (Index = 0; Index <  wordListSize; Index++) {
    printf ("%s\n", wordList[Index]);
  }
  printf ("\n");
}


#define  MAX_LEN  11
struct  MY_QUEUE {
  char *Str;
  int  Deepth;
};



bool mVisisted[MAX_LEN];
struct MY_QUEUE  mQueue[MAX_LEN];
int  Begin;
int  End;


bool
MyMemCmp (
  char  *Src,
  char  *Des,
  int   Size
 )
{
  int  Index;

  for (Index = 0; Index < Size; Index++) {
    if (Src[Index] != Des[Index]) {
      return false;
    }
  }
  return true;
}

//
// check is whether a similar string.
// What is similar string. Two strings which they are only one character is different.
//
bool
IsSimilarString (
  char   *Src,
  char   *Des,
  int    Len
  )
{
  int  DiffCount;
  int  Index;

  DiffCount = 0;

  for (Index = 0; Index < Len; Index++) {
    if (Src[Index] != Des[Index]) {
      if (DiffCount > 0) {
        return false;
      }
      DiffCount++;
    }
  }
  return true;

}
//
//A gene string can be represented by an 8-character long string, with choices
//from 'A', 'C', 'G', and 'T'.
//
//Suppose we need to investigate a mutation from a gene string start to a gene
//string end where one mutation is defined as one single character changed in the
//gene string.
//
//For example, "AACCGGTT" --> "AACCGGTA" is one mutation.
//There is also a gene bank bank that records all the valid gene mutations.
//A gene must be in bank to make it a valid gene string.
//
//Given the two gene strings start and end and the gene bank bank, return the
//minimum number of mutations needed to mutate from start to end. If there is
//  no such a mutation, return -1.
//
//Note that the starting point is assumed to be valid, so it might not be included
//in the bank.
//
//Runtime: 0 ms
//Memory Usage: 5.8 MB
//
int minMutation(char * start, char * end, char ** bank, int bankSize){
  int              Len;
  int              Index;
  int              Des;
  int              CurrentDeepth;
  struct MY_QUEUE  *Item;


  //
  // Almost same with 127_Word_Ladder. The solution is based on this solution to
  // do some change to fit this question description.
  //
  //
  // Try to find teh end word is weather in the list. if not, reuturn 0 to indicate
  // no such sequence exists.
  //
  Des = -1;
  for (Index = 0; Index < bankSize; Index++) {
    if (MyMemCmp (end, bank[Index], 8)) {
      Des = Index;
      break;
    }
  }
  if (Des == -1) {
    return -1;
  }

  //
  // Init Queue information.
  //
  Begin = 0;
  End = 0;
  memset (mVisisted, 0, MAX_LEN);
  for (Index = 0; Index < bankSize; Index++) {
    if (MyMemCmp (start, bank[Index], 8)) {
      mQueue[End].Str = bank[Index];
      mQueue[End].Deepth = 1;
      mVisisted[Index] = true;
      End++;
      break;
    }
  }
  if (End == 0) {
    mQueue[End].Str = start;
    mQueue[End].Deepth = 1;
    End++;
  }

  while (true) {
    Item  = &mQueue[Begin++];
    for (Index = 0; Index < bankSize; Index++) {
      if (!mVisisted[Index] && IsSimilarString (Item->Str, bank[Index], 8)) {
        if (Index == Des) {
          return  Item->Deepth;
        }
        mQueue[End].Str    = bank[Index];
        mQueue[End].Deepth = Item->Deepth + 1;
        mVisisted[Index] = true;
        End++;
      }
    }
    if (Begin == End) {
      break;
    }
  }
  return -1;
}
//
//Example 1:
//
//Input: start = "AACCGGTT", end = "AACCGGTA", bank = ["AACCGGTA"]
//Output: 1
//Example 2:
//
//Input: start = "AACCGGTT", end = "AAACGGTA", bank = ["AACCGGTA","AACCGCTA","AAACGGTA"]
//Output: 2
//Example 3:
//
//Input: start = "AAAAACCC", end = "AACCCCCC", bank = ["AAAACCCC","AAACCCCC","AACCCCCC"]
//Output: 3
//
main (
  void
  )
{
  char *wordListTemp[1] =  {"AACCGGTA"};
  char *wordListTemp2[3] = {"AACCGGTA","AACCGCTA","AAACGGTA"};
  char *wordListTemp3[3] = {"AAAACCCC","AAACCCCC","AACCCCCC"};



  printf ("The minMutation is %d\n", minMutation ("AACCGGTT", "AACCGGTA", wordListTemp, 1));
  printf ("The minMutation is %d\n", minMutation ("AACCGGTT", "AAACGGTA", wordListTemp2, 3));
  printf ("The minMutation is %d\n", minMutation ("AAAAACCC", "AACCCCCC", wordListTemp3, 3));

}
