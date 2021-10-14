#include <stdio.h>
#include <stdbool.h>

//
// ========================================== Recursion Example Start ==========================================
//
void TraverseStudyRecurison(char** Array, int *FillIndex, char* Stack, int Top, int LeftCount, int RightCount)
{
  if(LeftCount == 0 && RightCount == 0) {
//    memcpy (Array[*FillIndex], Stack, Top + 1);
    *FillIndex += 1;
    return ;
  }
  if(LeftCount != 0) {
    Stack[Top] = '(';
    printf ("LeftCount  -- leftCount = %d and rightCount = %d  and use leftCount = %d and rightCount = %d to call..\n", LeftCount, RightCount, LeftCount - 1, RightCount);
    TraverseStudyRecurison(Array, FillIndex, Stack, Top + 1, LeftCount - 1, RightCount);
  }
//  if(RightCount > LeftCount) {
  if(RightCount != 0) {
    Stack[Top] = ')';
    printf ("RightCount -- leftCount = %d and rightCount = %d  and use leftCount = %d and rightCount = %d to call..\n", LeftCount, RightCount, LeftCount, RightCount - 1);
    TraverseStudyRecurison(Array, FillIndex, Stack, Top + 1, LeftCount, RightCount - 1);
  }
}
////
//// TODO: If we can make the code to return is early is possible than the performance cna be improved.
////       We can enhance the algorithm to return  "if(LeftCount != 0) {" and  "if(RightCount > LeftCount) {"
////       In the begin of Traverse function.
////
//void Traverse(char** Array, int *FillIndex, char* Stack, int Top, int LeftCount, int RightCount)
//{
//  if(LeftCount == 0 && RightCount == 0) {
//    memcpy (Array[*FillIndex], Stack, Top + 1);
//    *FillIndex += 1;
//    return ;
//  }
//  if(LeftCount != 0) {
//    Stack[Top] = '(';
//    Traverse(Array, FillIndex, Stack, Top + 1, LeftCount - 1, RightCount);
//  }
//  if(RightCount > LeftCount) {
//    Stack[Top] = ')';
//    Traverse(Array, FillIndex, Stack, Top + 1, LeftCount, RightCount - 1);
//  }
//}

//
// Calculate the space to allocate
int CatalanRecursion (int Count) {
  int Result;
  int Index;

  Result = 1;
  for(Index = 2 * Count; Index > Count; Index--) {
    Result *= Index;
  }
  for(Index = Count; Index >= 1; Index--) {
    Result /= Index;
  }
  return Result /(Count + 1);
}

//
// 7ms version
//
char** generateParenthesisRecurison(int n, int* returnSize)
{
  char     **Array;
  int      Index;
  char     *Stack;
  int      LeftCount;
  int      RightCount;
  int      FillIndex;
  int      Top;
  char     *Ptr;

  if (n == 0) {
    return NULL;
  }
  *returnSize = CatalanRecursion (n);

  Array = (bool **)malloc (*returnSize * sizeof (char *));
  for(Index = 0; Index < *returnSize; Index++) {
    Array[Index] = (char *)malloc (2 * n + 1);
  }
//  //
//  // Using double pointer and one malloc call
//  //
//  Array = (char **) malloc ((sizeof (char *) * *returnSize) + (*returnSize) * (2 * n + 1));
//  Ptr = (char *)(Array + *returnSize);
//  for(Index = 0; Index < *returnSize; Index++) {
//    Array[Index] = (Ptr + (2 * n + 1) * Index);
//  }

  Stack = (char*)malloc(sizeof (char) * 2 * n + 1);
  Stack[2 * n] = 0;
  Top = 0;
  LeftCount = n;
  RightCount = n;
  FillIndex = 0;
  TraverseStudyRecurison(Array, &FillIndex, Stack, Top, LeftCount, RightCount);
  return Array;
}


//
// ========================================== Recursion Example End ==========================================
//
//
// ========================================== First Solution Start ==========================================
//
//
// TODO: If we can make the code to return is early is possible than the performance cna be improved.
//       We can enhance the algorithm to return  "if(LeftCount != 0) {" and  "if(RightCount > LeftCount) {"
//       In the begin of Traverse function.
//
void Traverse(char** Array, int *FillIndex, char* Stack, int Top, int LeftCount, int RightCount) {

  if(LeftCount == 0 && RightCount == 0) {
    memcpy (Array[*FillIndex], Stack, Top + 1);
    *FillIndex += 1;
    return ;
  }
  if(LeftCount != 0) {
    Stack[Top] = '(';
    Traverse(Array, FillIndex, Stack, Top + 1, LeftCount - 1, RightCount);
  }
  if(RightCount > LeftCount) {
    Stack[Top] = ')';
    Traverse(Array, FillIndex, Stack, Top + 1, LeftCount, RightCount - 1);
  }
}

//
// Calculate the space to allocate
int Catalan (int Count) {
  int Result;
  int Index;

  Result = 1;
  for(Index = 2 * Count; Index > Count; Index--) {
    Result *= Index;
  }
  for(Index = Count; Index >= 1; Index--) {
    Result /= Index;
  }
  return Result /(Count + 1);
}
//
// 7ms version
//
char** generateParenthesis(int n, int* returnSize)
{
  char     **Array;
  int      Index;
  char     *Stack;
  int      LeftCount;
  int      RightCount;
  int      FillIndex;
  int      Top;
  char     *Ptr;

  if (n == 0) {
    return NULL;
  }
  *returnSize = Catalan (n);

  Array = (bool **)malloc (*returnSize * sizeof (char *));
  for(Index = 0; Index < *returnSize; Index++) {
    Array[Index] = (char *)malloc (2 * n + 1);
  }
//  //
//  // Using double pointer and one malloc call
//  //
//  Array = (char **) malloc ((sizeof (char *) * *returnSize) + (*returnSize) * (2 * n + 1));
//  Ptr = (char *)(Array + *returnSize);
//  for(Index = 0; Index < *returnSize; Index++) {
//    Array[Index] = (Ptr + (2 * n + 1) * Index);
//  }

  Stack = (char*)malloc(sizeof (char) * 2 * n + 1);
  Stack[2 * n] = 0;
  Top = 0;
  LeftCount = n;
  RightCount = n;
  FillIndex = 0;
  Traverse(Array, &FillIndex, Stack, Top, LeftCount, RightCount);
  return Array;
}
//
// ========================================== First Solution End ==========================================
//
//
// ========================================== Second Solution Start ==========================================
//
typedef struct wrapper_header wrapper;
struct wrapper_header {
  char** parens;
  int to_fill;
  int n;
};

// Calculate the space to allocate
int catalan(int n) {
  int res = 1;
  for(int i = 2 * n; i > n; i--) {
    res *= i;
  }
  for(int i = n; i >= 1; i--) {
    res /= i;
  }
  return res/(n + 1);
}

/*
 * w : a wrapper that contains 1) the result to return
 *                             2) which index to fill for the result
 *                             3) the integer n
 * index : next index to fill for the current string
 * curr : the string being processed
 * left : how much left parens curr contains
 */
void helper(wrapper* w, int index, char* curr, int left) {
  int n = w -> n;
  if(index > 2 * n) {
    if(curr != NULL) free(curr);
    return;
  }
  if(index == 2 * n && left == n) {
    curr[2 * n] = '\0'; // Finishing work
    w -> parens[w -> to_fill] = curr;
    (w -> to_fill)++; // Increment w 2) by one
    return;
  }
  int right = index - left;
  if(left < n && left - right >= 1) { // Both left and right paren is OK
    char* copy = (char *)calloc(2 * n + 1, sizeof(char)); // Create a copy for branching off
    for(int i = 0; i < index; i++) copy[i] = curr[i];
    curr[index] = '(';
    copy[index] = ')';
    helper(w, index + 1, curr, left + 1);
    helper(w, index + 1, copy, left);
  }
  else if (left < n) { // Can put more left paren
    curr[index] = '(';
    helper(w, index + 1, curr, left + 1);
  }
  else { // Can put more right paren
    curr[index] = ')';
    helper(w, index + 1, curr, left);
  }
}
//
// 9ms version
//
char** generateParenthesis2(int n, int* returnSize) {
  int len = catalan(n);
  *returnSize = len;
  char** res = (char**) calloc(len, sizeof(char*));
  wrapper* w = (wrapper *) malloc(sizeof(wrapper));
  w -> parens = res;
  w -> to_fill = 0;
  w -> n = n;
  char* init = (char*) calloc(2 * n + 1, sizeof(char));
  helper(w, 0, init, 0);
  free(w);
  return res;
}

//
// ========================================== Second Solution End ==========================================
//
int
main (
  void
  )
{
  int    ReturnSize;
  char   **Result;
  int    Index;


//  Result = generateParenthesisRecurison(1, &ReturnSize);
//  printf ("\n\n");
//  Result = generateParenthesisRecurison(2, &ReturnSize);
  Result = generateParenthesis (2, &ReturnSize);
  printf ("The result is .....\n");
  for (Index = 0; Index < ReturnSize; Index++) {
     printf ("%s\n", Result[Index]);
  }



}