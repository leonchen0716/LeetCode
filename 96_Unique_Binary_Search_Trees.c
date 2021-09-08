#include <stdio.h>
#include <stdbool.h>



int numTrees(int n){
  int   Index1;
  int   Index;
  int   Record[20] = {0};

  if (n == 0 || n == 1) {
    return 1;
  }
  Record[0] = 1;

  for (Index = 1; Index <= n; Index++) {
    for (Index1 = 0; Index1 < Index; Index1++) {
      Record[Index] += Record[Index1] * Record[Index - Index1 -1];
    }
  }
  return Record[n];
}


int
main (
  void
  )
{
  int   Index;

  for (Index = 19; Index >= 0; Index--) {
    printf ("The result is %d\n", numTrees (Index));
  }
}