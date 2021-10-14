#include <stdio.h>
#include <stdbool.h>

#define ROUND_BRACKET    0
#define SQUARE_BRACKET   1
#define CURLY_BRACKET    2
#define NON_BRACKET      3
#define MAX_BRACKET_TYPE 3

int CurrentType[10000];
bool isValid(char * s){
  char Open[]  = {'(', '[', '{'};
  char Close[] = {')', ']', '}'};
  int Index;
  int TypeIndex;

  TypeIndex = 0;
  while (*s != 0) {
    for (Index = 0; Index < MAX_BRACKET_TYPE; Index++) {
      if (*s == Open[Index]) {
        CurrentType[TypeIndex] = Index;
        TypeIndex++;
        break;
      }
    }
    if (Index == MAX_BRACKET_TYPE) {
      if (TypeIndex == 0) {
        return false;
      }
      for (Index = 0; Index < MAX_BRACKET_TYPE; Index++) {
        if (*s == Close[Index]) {
          if (Index != CurrentType[TypeIndex - 1]) {
            return false;
          } else {
            TypeIndex--;
          }
          break;
        }
      }
      if (Index == MAX_BRACKET_TYPE) {
        return false;
      }
    }
    s++;
  }
  if (TypeIndex != 0) {
    return false;
  }
  return true;
}


int
main (
  void
  )
{
  char *Str1 = "()";
  char *Str2 = "()[]{}";
  char *Str3 = "(]";
  char *Str4 = "([)]";
  char *Str5 = "{[]}";
  printf ("The result is %s\n", isValid (Str1) ? "True" : "False");
  printf ("The result is %s\n", isValid (Str2) ? "True" : "False");
  printf ("The result is %s\n", isValid (Str3) ? "True" : "False");
  printf ("The result is %s\n", isValid (Str4) ? "True" : "False");
  printf ("The result is %s\n", isValid (Str5) ? "True" : "False");
}