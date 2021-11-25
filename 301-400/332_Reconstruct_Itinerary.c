#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

void
PrintStringArray (char **matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %s\n", matrix[Row]);
  }
  printf ("\n");
}


void
PrintStringFromTwoDimensionalArray (char ***matrix, int Size, int ColSize) {

  int Row;
  int Col;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("[");
    for (Col = 0; Col < ColSize; Col++) {
      printf ("\"%s\"", matrix[Row][Col]);
      if (Col != ColSize - 1) {
        printf (", ");
      }
    }
    printf ("]\n");
  }
  printf ("\n");
}



typedef struct  _TRIE      TRIE;
typedef struct  _TICKET    TICKET;

struct  _TICKET {
  char    *Name;
  TICKET  *Next;
};

struct     _TRIE {
  TICKET  *Next;
  char    *Name;
  TRIE    *Trie[26];
};


int MyStrCmp (char *Src, char *Dst) {
  int Index;

  for (Index = 0; Index < 3; Index++) {
    if (Src[Index] > Dst[Index]) {
      return 1;
    } else if (Src[Index] < Dst[Index]) {
      return -1;
    }
  }
  return 0;
}


void TrieInsert(TRIE* Head, char * Word) {
  TICKET   *Ticket;
  TICKET   *Node;
  TICKET   *Pre;

  Ticket = (TICKET *)calloc (1, sizeof (TICKET));
  Ticket->Name = Word;

  if (Head->Next == NULL) {
    Head->Next = Ticket;
    return;
  }
  Node = Head->Next;
  Pre = NULL;
  while (Node != NULL) {
    if (MyStrCmp (Node->Name, Ticket->Name) == 1) {
      if (Pre == NULL) {
        Ticket->Next = Head->Next;
        Head->Next   = Ticket;
      } else {
        Ticket->Next = Pre->Next;
        Pre->Next    = Ticket;
      }
      return;
    }
    Pre = Node;
    Node = Node->Next;
  }
  Pre->Next = Ticket;
}

TRIE * TrieCreate(TRIE* Head, char * Word) {
  int  Index;

  for (Index = 0; Index < 3; Index++) {
    if (Head->Trie[Word[Index] - 'A'] == NULL) {
      Head->Trie[Word[Index] - 'A'] = calloc (1, sizeof (TRIE));
    }
    Head =  Head->Trie[Word[Index] - 'A'];
  }
  Head->Name = Word;
  return Head;
}

TRIE * TrieSearch(TRIE  *Head, char *Word) {
  int  Index;

  for (Index = 0; Index < 3; Index++) {
    if (Head->Trie[Word[Index] - 'A'] == NULL) {
      return NULL;
    }
    Head = Head->Trie[Word[Index] - 'A'];
  }
  return Head;
}

bool Dfs (TRIE     *Head, char *Word, char **ReturnBuffer, int UsedSize, int Totalsize) {
  TRIE     *Trie;
  TICKET   *Node;
  TICKET   *Pre;
  TICKET   *Current;

//  printf ("Found %s....\n", Word);
  Trie = TrieSearch (Head, Word);
  Node = NULL;
  if (Trie != NULL) {
    Node = Trie->Next;
  }
  if (Node == NULL) {
//    printf ("UsedSize is %d and TotalSize is %d\n", UsedSize, Totalsize);
    if (UsedSize != Totalsize) {
      return false;
    }
    return true;
  }

  Pre = NULL;
  while (Node != NULL) {
    Current = Node;
    //
    // remove node to indicate the node has been used.
    //
    if (Pre == NULL) {
      Trie->Next = Current->Next;
    } else {
      Pre->Next = Current->Next;
    }
//    printf ("Current name is %s\n", Current->Name);
    ReturnBuffer[UsedSize] = Current->Name;
//    PrintStringArray (ReturnBuffer, UsedSize + 1);
    if (Dfs (Head, Current->Name, ReturnBuffer, UsedSize + 1, Totalsize)) {
      return true;
    }
    //
    // Insert node back to indicate the node has been not used.
    //
    if (Pre == NULL) {
      Current->Next = Trie->Next;
      Trie->Next = Current;
    } else {
      Current->Next = Pre->Next;
      Pre->Next     = Current;
    }
    Pre = Node;
    Node = Node->Next;
  }
  return false;
}


void PrintGraph (TRIE     *Head, char *** tickets, int ticketsSize) {
  int     Index;
  TRIE    *Trie;
  TICKET  *Ticket;

  printf ("Enter PrintGraph ()\n");
  printf ("\n");
  for (Index = 0; Index < ticketsSize; Index++) {
    Trie = TrieSearch (Head, tickets[Index][0]);
    Ticket = Trie->Next;
    printf ("[%s]", Trie->Name);
    while (Ticket != NULL) {
      printf ("->%s", Ticket->Name);
      Ticket = Ticket->Next;
    }
    printf ("\n");
  }
}

//
// You are given a list of airline tickets where tickets[i] = [fromi, toi] represent the
// departure and the arrival airports of one flight. Reconstruct the itinerary in order
// and return it.
//
// All of the tickets belong to a man who departs from "JFK", thus, the itinerary must begin
// with "JFK". If there are multiple valid itineraries, you should return the itinerary that
//   has the smallest lexical order when read as a single string.
//
// For example, the itinerary ["JFK", "LGA"] has a smaller lexical order than ["JFK", "LGB"].
// You may assume all tickets form at least one valid itinerary. You must use all the tickets
// once and only once.
//
// Input: tickets = [["MUC","LHR"],["JFK","MUC"],["SFO","SJC"],["LHR","SFO"]]
// Output: ["JFK","MUC","LHR","SFO","SJC"]
//
// Input: tickets = [["JFK","SFO"],["JFK","ATL"],["SFO","ATL"],["ATL","JFK"],["ATL","SFO"]]
// Output: ["JFK","ATL","JFK","SFO","ATL","SFO"]
// Explanation: Another possible reconstruction is ["JFK","SFO","ATL","JFK","ATL","SFO"] but it
// is larger in lexical order.
//
// Runtime: 16 ms
// Memory Usage: 9.4 MB
//
char ** findItinerary(char *** tickets, int ticketsSize, int* ticketsColSize, int* returnSize){

  TRIE     *Head;
  TRIE     *Node;
  char     **ReturnBuffer;
  char     *Start;
  int      Index;

  *returnSize = ticketsSize + 1;
  ReturnBuffer = (char **)malloc (*returnSize * sizeof (char *));

  //
  // Init graph.
  // 1. Using TRIE to store node because it only has 3 uupper case English letters.
  // 2. Sort from smaller lexical to higher lexical.
  // 3. Using List to store it so we can easy to remove and it back.
  //
  Head = (TRIE *)calloc (1, sizeof (TRIE));
  for (Index = 0; Index < ticketsSize; Index++) {
    Node = TrieSearch (Head, tickets[Index][0]);
    if (Node == NULL) {
      Node = TrieCreate(Head, tickets[Index][0]);
    }
    TrieInsert (Node, tickets[Index][1]);
  }
//  PrintGraph (Head, tickets, ticketsSize);

  //
  // Using DFS to find result, Once the first one is found. it must be the smallest
  // lexical order result so return true directly to terminate the search.
  //
  Start = (char *)malloc (4 * sizeof (char));
  strcpy (Start, "JFK");
  ReturnBuffer[0] = Start;
  Dfs (Head, Start, ReturnBuffer, 1, *returnSize);

  return ReturnBuffer;
}


int
main (
  void
  )
{
  char *Matrix1Temp[4][2] = {{"MUC","LHR"}, {"JFK","MUC"}, {"SFO","SJC"}, {"LHR","SFO"}};
  char ***Matrix1;
  char *Matrix2Temp[5][2] = {{"JFK","SFO"}, {"JFK","ATL"}, {"SFO","ATL"}, {"ATL","JFK"}, {"ATL","SFO"}};
  char ***Matrix2;
  char *Matrix3Temp[3][2] = {{"JFK","KUL"}, {"JFK","NRT"}, {"NRT","JFK"}};
  char ***Matrix3;
  int  Index;
  int  Index1;
  int  ColSize;
  int  ReturnSize;
  char **ReturnBuffer;

  Matrix1 = (char ***)malloc (4 * sizeof (char **));
  for (Index = 0; Index < 4; Index++) {
    Matrix1[Index] = (char **)malloc (2 * sizeof (char *));
    for(Index1 = 0; Index1 < 2; Index1++) {
      Matrix1[Index][Index1] = (char *)malloc (4 * sizeof (char));
      strcpy (Matrix1[Index][Index1], Matrix1Temp[Index][Index1]);
    }
  }
  PrintStringFromTwoDimensionalArray (Matrix1, 4, 2);

  ColSize = 2;
  ReturnBuffer = findItinerary (Matrix1, 4, &ColSize, &ReturnSize);
  PrintStringArray (ReturnBuffer, ReturnSize);

  Matrix2 = (char ***)malloc (5 * sizeof (char **));
  for (Index = 0; Index < 5; Index++) {
    Matrix2[Index] = (char **)malloc (2 * sizeof (char *));
    for(Index1 = 0; Index1 < 2; Index1++) {
      Matrix2[Index][Index1] = (char *)malloc (4 * sizeof (char));
      strcpy (Matrix2[Index][Index1], Matrix2Temp[Index][Index1]);
    }
  }
  PrintStringFromTwoDimensionalArray (Matrix2, 5, 2);
  ColSize = 2;
  ReturnBuffer = findItinerary (Matrix2, 5, &ColSize, &ReturnSize);
  PrintStringArray (ReturnBuffer, ReturnSize);


  Matrix3 = (char ***)malloc (3 * sizeof (char **));
  for (Index = 0; Index < 3; Index++) {
    Matrix3[Index] = (char **)malloc (2 * sizeof (char *));
    for(Index1 = 0; Index1 < 2; Index1++) {
      Matrix3[Index][Index1] = (char *)malloc (4 * sizeof (char));
      strcpy (Matrix3[Index][Index1], Matrix3Temp[Index][Index1]);
    }
  }
  PrintStringFromTwoDimensionalArray (Matrix3, 3, 2);
  ColSize = 2;
  ReturnBuffer = findItinerary (Matrix3, 3, &ColSize, &ReturnSize);
  PrintStringArray (ReturnBuffer, ReturnSize);
}








