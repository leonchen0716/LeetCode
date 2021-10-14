#include <stdio.h>
#include <stdbool.h>

//
// 0 ms example. Copy from LeetCode
//
/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
char s[32];
void step(int n,int l,int r,char** ans,int* cnt){
    //printf("step: num=%d, l=%d, r=%d\n",num,l,r);
    if(r>l || l>n) return;
    if(l+r == 2*n){
        ans[*cnt]=malloc(sizeof(char)*(2*n+1));
        strncpy(ans[*cnt],s,2*n);
        ans[*cnt][2*n]='\0';
        //printf("%d: %s\n",cnt,ans[cnt][2*n]);
        (*cnt)++;
        return;
    }
    s[l+r]='('; step(n, l+1, r, ans,cnt);
    s[l+r]=')'; step(n, l, r+1, ans,cnt);
}

//
// 0 ms version
//
char ** generateParenthesis(int n, int* returnSize){
    char** ans = malloc(sizeof(char*)*2048);
    *returnSize=0;
    step(n,0,0,ans,returnSize);
    return ans;
}

int
main (
  void
  )
{
  int    ReturnSize;
  char   **Result;
  int    Index;


  Result = generateParenthesis(2, &ReturnSize);

  printf ("The result is .....\n");
  for (Index = 0; Index < ReturnSize; Index++) {
     printf ("%s\n", Result[Index]);
  }



}