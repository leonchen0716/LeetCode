#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>



int lengthOfLastWord(char * s){
  int Len;
  int EndofWord;
  int Index;

  Len = strlen (s);

  for (Index = Len - 1; Index >= 0; Index--) {
    if (isspace (s[Index])) {
      continue;
    }
    EndofWord = Index;
    for (Index = EndofWord - 1; Index >= 0; Index--) {
      if (isspace (s[Index])) {
        break;
      }
    }
    return EndofWord - Index;
  }

  return 0;
}


main (
  void
  )
{

  printf ("%d\n", lengthOfLastWord ("Hello World"));
  printf ("%d\n", lengthOfLastWord ("Hello"));
  printf ("%d\n", lengthOfLastWord ("   fly me   to   the moon  "));
  printf ("%d\n", lengthOfLastWord ("luffy is still joyboy"));

}