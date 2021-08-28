#include <stdio.h>
#include <stdLib.h>
#include <stdbool.h>

printSpath (char * Spath, int Len) {

  int  Index;

  for (Index = 0; Index < Len; Index++) {
    printf ("%c",Spath[Index]);
  }
  printf ("\n");
}
//
//Given a string path, which is an absolute path (starting with a slash '/') to a file or directory in a Unix-style file system, convert it to the simplified canonical path.
//
//In a Unix-style file system, a period '.' refers to the current directory, a double period '..' refers to the directory up a level, and any multiple consecutive slashes (i.e. '//') are treated as a single slash '/'. For this problem, any other format of periods such as '...' are treated as file/directory names.
//
//The canonical path should have the following format:
//
//The path starts with a single slash '/'.
//Any two directories are separated by a single slash '/'.
//The path does not end with a trailing '/'.
//The path only contains the directories on the path from the root directory to the target file or directory (i.e., no period '.' or double period '..')
//Return the simplified canonical path.
//
//Input: path = "/a/./b/../../c/"
//Output: "/c"
//
char * simplifyPath(char * path){
  int  Len;
  char *Spath;
  int  Index;
  int  Start;
  int  SPathIndex;

  Len = strlen (path);
  Spath = calloc (Len + 1, sizeof (char));
  Spath[0] = path[0];
  SPathIndex = 1;

  for (Index = 1; Index < Len; Index++) {
    //
    // Handle 1. "." case first "./" or "."
    //        2. "/"
    // skip both of these two cases.
    //
    if (path[Index] == '/' ||
       (path[Index] == '.' && (path[Index + 1] == '/' ||  path[Index + 1] == 0))) {
      continue;
    //
    // Handle ".." case first "../" or ".."
    //
    } else if (path[Index] == '.' && path[Index + 1] == '.' && (path[Index + 2] == '/'  || path[Index + 2] == 0)) {
      //
      // .. case
      // 1. No operation if in root.
      // 2. remove previous folder if not in root.
      //
      if (SPathIndex != 1) {
        while (Spath[SPathIndex - 1] != '/') {
          SPathIndex--;
        }
        //
        // need prevent from removing root.
        //
        if (SPathIndex != 1) {
          SPathIndex--;
        }
      }
      Index++;
    //
    // other case.
    //
    } else {
      Start = Index;
      Index++;
      while (path[Index] != '/' && path[Index] != 0) {
        Index++;
      }
      if (SPathIndex != 1) {
        Spath[SPathIndex++] = '/';
      }
      memcpy (&Spath[SPathIndex], &path[Start], Index - Start);
      SPathIndex += (Index - Start);
      Index--;
    }
  }
  Spath[SPathIndex] = 0;
  return Spath;
}

void
main (
  void
  )
{
  printf ("The path is \"%s\"\n", simplifyPath ("/home/"));
  printf ("The path is \"%s\"\n", simplifyPath ("/.../"));
  printf ("The path is \"%s\"\n", simplifyPath ("/home//foo/"));
  printf ("The path is \"%s\"\n", simplifyPath ("/a/./b/../../c/"));
  printf ("The path is \"%s\"\n", simplifyPath ("/a/../../b/../c//.//"));
  printf ("The path is \"%s\"\n", simplifyPath ("/..hidden"));
}