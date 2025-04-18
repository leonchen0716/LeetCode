#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>


#define SWAP(x,y) {int t; t = x; x = y; y = t;}
#define SWAP_CHAR(x,y) {char *t; t = x; x = y; y = t;}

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
// Runtime  0    ms  Beats  100.00%
// Memory   8.29 MB  Beats  93.01%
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
  for (Index = 2; Index <= n ; Index++) {
    if ((strlen (Current) * 2 - 1) > NextBase) {
      NextBase *= 2;
      Next = realloc (Next, NextBase);
    }
    CharToArray (Current, Next);
    SWAP_CHAR (Current, Next);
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
  char  *Result;

  Result = countAndSay(3);
  if (strcmp (Result, "21") == 0) {
    printf ("The countAndSay(3) is 21 and result is passed\n");
  } else {
    printf ("The countAndSay(3) expected result is 21 but result is %s. The Result is failed.\n", Result);
  }

  Result = countAndSay(4);
  if (strcmp (Result, "1211") == 0) {
    printf ("The countAndSay(4) is 1211 and result is passed\n");
  } else {
    printf ("The countAndSay(4) expected result is 1211 but result is %s. The Result is failed.\n", Result);
  }
}