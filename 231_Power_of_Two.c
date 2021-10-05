#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

//void MyFree (__deref_opt_inout_opt void **Buffer ) {
void MyFree (__deref_opt_inout_opt void **Buffer ) {
  if (Buffer != NULL && *Buffer != NULL) {
     Buffer = NULL;
  }
}

void
main (
  void
  )
{
  int  *Memory;
  int  Test;

  Test = 1;

  Memory = NULL;

  MyFree (&Memory);
  MyFree (NULL);
  Memory = &Test;
  MyFree (&Memory);
  Test = *Memory;
}
