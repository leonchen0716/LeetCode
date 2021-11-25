#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

PrintTwoDimensionalArray (int ** matrix, int matrixSize, int matrixColSize) {

  int Row;
  int Col;

  printf ("\n");
  for (Row = 0; Row < matrixSize; Row++) {
    for (Col = 0; Col < matrixColSize; Col++) {
       printf ("  %3d", matrix [Row][Col]);
    }
    printf ("\n");
  }
  printf ("\n");

}

typedef struct  _TRIE       TRIE;
typedef struct  _LIST       LIST;
typedef struct  _RESOURCE   RESOURCE;

struct  _LIST {
  int   Index;
  LIST  *Next;
};

struct  _TRIE {
  int   Index;
  LIST  *List;
  TRIE  *Trie[26];
};

struct  _RESOURCE {
  int  AllocatedSize;
  int  UsedSize;
  int  **Buffer;


};


bool IsPalindrome (char *Str, int Len) {
  int  Left;
  int  Right;

  Left  = 0;
  Right = Len - 1;
  while (Left < Right) {
    if (Str[Left++] != Str[Right--]) {
      return false;
    }
  }
  return true;

}

void AddResource (RESOURCE *Resource, int Start, int End) {

  int  *Buffer;

  if (Resource->AllocatedSize == Resource->UsedSize) {
    Resource->AllocatedSize *= 2;
    Resource->Buffer = (int **)realloc (Resource->Buffer, Resource->AllocatedSize * sizeof (int *));
  }
  Buffer = (int *)malloc (2 * sizeof (int));
  Buffer[0] = Start;
  Buffer[1] = End;
  Resource->Buffer[Resource->UsedSize++] = Buffer;
}

void AddList (TRIE* Trie, int Index) {
  LIST  *List;
  LIST  *Temp;

  List = calloc (1, sizeof (LIST));
  List->Index = Index;
  Temp = Trie->List;
  Trie->List = List;
  List->Next = Temp;
}

TRIE* TrieCreate() {

  TRIE     *Trie;

  Trie        = calloc (1, sizeof (TRIE));
  Trie->Index = -1;
  return Trie;
}


void TrieInsert(TRIE* Trie, char *Word, int Offset) {
  int   Len;
  int   Index;

  Len = strlen (Word);
  for (Index = Len - 1; Index >= 0; Index--) {
    if (Trie->Trie[Word[Index] - 'a'] == NULL) {
      Trie->Trie[Word[Index] - 'a'] = calloc (1, sizeof (TRIE));
      Trie->Trie[Word[Index] - 'a']->Index = -1;
    }
    if (IsPalindrome (Word, Index + 1)) {
      AddList (Trie, Offset);
    }
    Trie = Trie->Trie[Word[Index] - 'a'];
  }
//  printf ("Add %d offset to List\n", Offset);
  AddList (Trie, Offset);
//  printf ("Trie Index is %d\n", Offset);
  Trie->Index = Offset;

}

void TrieSearch(TRIE* Trie, char *Word, int Offset, RESOURCE *Resource) {
  int   Len;
  int   Index;
  LIST  *List;
  //
  //  1st case : prefix of String a + latter part of a(palindrome) + whole String b = new palindrome.
  //  2nd case : whole String a + prefix of String b(palindrome) + suffix of String b = new palindrome.
  //
  Len = strlen (Word);
  for (Index = 0; Index < Len; Index++) {
    if (Trie->Index >= 0 && Trie->Index != Offset && IsPalindrome (&Word[Index], Len - Index)) {
//      printf ("1. Find Resource....\n");
      AddResource (Resource, Offset, Trie->Index);
    }
    Trie = Trie->Trie[Word[Index] - 'a'];
    if (Trie == NULL) {
      return;
    }
  }

  List = Trie->List;

  while (List != NULL) {
//    printf ("2. Find Resource....\n");
    if (Offset != List->Index) {
//      printf ("3. Find Resource....\n");
      AddResource (Resource, Offset, List->Index);
    }
    List = List->Next;
  }
}
//
// Runtime: 304 ms
// Memory Usage: 293.1 MB
//
//
//Given a list of unique words, return all the pairs of the distinct indices (i, j) in the given list,
//so that the concatenation of the two words words[i] + words[j] is a palindrome.
//
int** palindromePairs(char ** words, int wordsSize, int* returnSize, int** returnColumnSizes){
  TRIE         *Trie;
  int          Index;
  RESOURCE     Resource;

  Trie = TrieCreate ();
  for (Index = 0; Index < wordsSize; Index++) {
    TrieInsert (Trie, words[Index], Index);
  }

  //
  // Init Resource....
  //
  Resource.Buffer = (int **)malloc (10 * sizeof (int *));
  Resource.AllocatedSize = 10;
  Resource.UsedSize      = 0;


  for (Index = 0; Index < wordsSize; Index++) {
    TrieSearch (Trie, words[Index], Index, &Resource);
  }

  *returnSize         = Resource.UsedSize;
  *returnColumnSizes  = malloc (Resource.UsedSize * sizeof (int));
  for (Index = 0; Index < Resource.UsedSize; Index++) {
    (*returnColumnSizes)[Index] = 2;
  }
  return Resource.Buffer;
}

void
main (
  void
  )
{
  //
  // Input: words = ["abcd","dcba","lls","s","sssll"]
  // Output: [[0,1],[1,0],[3,2],[2,4]]
  // Explanation: The palindromes are ["dcbaabcd","abcddcba","slls","llssssll"]
  //
  // Input: words = ["bat","tab","cat"]
  // Output: [[0,1],[1,0]]
  // Explanation: The palindromes are ["battab","tabbat"]
  //
  // Input: words = ["a",""]
  // Output: [[0,1],[1,0]]
  //

  char  *Words1[5] = {"abcd","dcba","lls","s","sssll"};
  char  *Words2[3] = {"bat","tab","cat"};
  char  *Words3[2] = {"a",""};
  char  *Words4[4] = {"a","abc","aba",""};
  char  *Words5[2] = {"aba",""};
  char  *Words6[6] = {"a","b","c","ab","ac","aa"};
  char  *Words7[2] = {"a", "ab"};

  int   ReturnSize;
  int   *ReturnColSize;
  int   **ReturnBuffer;


  ReturnBuffer = palindromePairs (Words1, 5, &ReturnSize, &ReturnColSize);
  PrintTwoDimensionalArray (ReturnBuffer, ReturnSize, ReturnSize == 0 ? 0 : ReturnColSize[0]);
  ReturnBuffer = palindromePairs (Words2, 3, &ReturnSize, &ReturnColSize);
  PrintTwoDimensionalArray (ReturnBuffer, ReturnSize, ReturnSize == 0 ? 0 : ReturnColSize[0]);
  ReturnBuffer = palindromePairs (Words3, 2, &ReturnSize, &ReturnColSize);
  PrintTwoDimensionalArray (ReturnBuffer, ReturnSize, ReturnSize == 0 ? 0 : ReturnColSize[0]);
  ReturnBuffer = palindromePairs (Words4, 4, &ReturnSize, &ReturnColSize);
  PrintTwoDimensionalArray (ReturnBuffer, ReturnSize, ReturnSize == 0 ? 0 : ReturnColSize[0]);
  ReturnBuffer = palindromePairs (Words5, 2, &ReturnSize, &ReturnColSize);
  PrintTwoDimensionalArray (ReturnBuffer, ReturnSize, ReturnSize == 0 ? 0 : ReturnColSize[0]);
  ReturnBuffer = palindromePairs (Words6, 6, &ReturnSize, &ReturnColSize);
  PrintTwoDimensionalArray (ReturnBuffer, ReturnSize, ReturnSize == 0 ? 0 : ReturnColSize[0]);
  ReturnBuffer = palindromePairs (Words7, 2, &ReturnSize, &ReturnColSize);
  PrintTwoDimensionalArray (ReturnBuffer, ReturnSize, ReturnSize == 0 ? 0 : ReturnColSize[0]);
//
// [[0,3],[3,0],[2,3],[3,2]]
//
}




