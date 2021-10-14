#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>


#define SWAP(x,y) {int t; t = x; x = y; y = t;}

void
CharToArray (
  char   *Src,
  char   *Dst
  )
{
  int Index;
  int DstIndex;
  int Count;

  DstIndex = 0;
  Count = 1;
  for (Index = 0; Src[Index] != 0; Index++) {
    if (Src[Index] == Src[Index + 1]) {
      Count++;
    } else {
      Dst[DstIndex++] = '0' + Count;
      Dst[DstIndex++] = Src[Index];
      Count = 1;
    }
  }
   Dst[DstIndex] = 0;
}

//
// Count previous is count ex: 2 will traslate '1' to '11' (one item 1)
// 1 -> '1'
// 2 -> '11'
// 3 -> '21'
// 4 -> '1211'
//
// Flow, when 1, the string is "1".
// 1. Allocate two memory fro using two different memory to store current and next strings.
// 2. make sure the memory is large enough before parsing in every loop.
// 3. calling CharToArray function to traslate the string from source to destination.
// 4. Swap Current and Next (Current <---> Next).
// 5. Finally, free Next and return Current.
//
char * countAndSay(int n){

  char *Current;
  char *Next;
  int  CurrentBase;
  int  NextBase;
  char *Temp;
  int  Index;

  CurrentBase = 0x10;
  Current = (char *)malloc (CurrentBase);

  Current[0] = '1';
  Current[1] = 0;
  if (n == 1) {
    return Current;
  }
  NextBase    = 0x10;
  Next = (char *)malloc (NextBase);
  for (Index = 2; Index < n +1; Index++) {
    if ((strlen (Current) * 2 - 1) > NextBase) {
      NextBase *= 2;
      Temp = Next;
      Next = malloc (NextBase);
      free (Temp);
    }
    CharToArray (Current, Next);
    Temp = Next;
    Next = Current;
    Current = Temp;
    SWAP (CurrentBase, NextBase);
  }
  free (Next);
  return Current;
}
void
main (
  void
  )
{
  printf ("The countAndSay(3) is %s\n", countAndSay(3));
}