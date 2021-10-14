#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

int cmp(const void *a, const void *b)
{
 return *(int *)a - *(int *)b;
}


void
main (
  void
  )
{
  int Buffer [] = {5,4,3,2,1}

  //
  // Ascending sort to {1,2,3,4,5}
  //
  qsort(Buffer, sizeof (Buffer) / sizeof (int), sizeof(int), cmp);
}