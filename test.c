#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#include <stdio.h>


#define N 9
void backTrack(int*, int*, int*, int*, int, void (*)(int*));
void print(int*);

int Count = 0;

void backTrack(int* column, int* slash, int* backSlash,
               int* queens, int i, void (*take)(int*)) {
    if(i >= N) {
        take(queens);
        Count++;
    }
    else {
        int j;
        for(j = 0; j < N; j++) {
            if(isVisitable(i, j, column, slash, backSlash)) {
                queens[i] = j;
                column[j] = slash[i + j] = backSlash[i - j + N] = 1;
                backTrack(column, slash, backSlash, queens, i + 1, take);
                column[j] = slash[i + j] = backSlash[i - j + N] = 0;
            }
        }
    }
}

int isVisitable(int i, int j, int* column, int* slash, int* backSlash) {
   return !(column[j] || slash[i + j] || backSlash[i - j + N]);
}

void print(int* queens) {
    int x, y;
    for(y = 0; y < N; y++) {
        for(x = 0; x < N; x++) {
            printf(" %c", queens[y] == x ? 'Q' : '.');
        }
        printf("\n");
    }
    printf("\n");
}


void backTrack(int* column, int* slash, int* backSlash,
               int* queens, int i, void (*take)(int*)) {
    if(i >= N) {
        take(queens);
        Count++;
    }
    else {
        int j;
        for(j = 0; j < N; j++) {
            if(isVisitable(i, j, column, slash, backSlash)) {
                queens[i] = j;
                column[j] = slash[i + j] = backSlash[i - j + N] = 1;
                backTrack(column, slash, backSlash, queens, i + 1, take);
                column[j] = slash[i + j] = backSlash[i - j + N] = 0;
            }
        }
    }
}

void TrackHelp (int* column, int* slash, int* backSlash,
               int* queens, int i, int N, int *returnSize, int* returnColumnSizes, char *** ReturnBuffer) {
    if(i >= N) {
       ReturnBuffer[*returnSize] = (char **)calloc (N, sizeof (char *));
       for (Index = 0; Index < N; Index++) {
         ReturnBuffer[*returnSize][Index] = (char **)calloc (N + 1, sizeof (char));
         memset (ReturnBuffer[*returnSize][Index], '.' , N);
       }
      for(y = 0; y < N; y++) {
        for(x = 0; x < N; x++) {
          if (queens[y] == x) {
            ReturnBuffer[y][x] = 'Q';
          }
        }
      }
      returnColumnSizes[Index] = N;
      (*returnSize)++;
    }
    else {
        int j;
        for(j = 0; j < N; j++) {
            if(isVisitable(i, j, column, slash, backSlash)) {
                queens[i] = j;
                column[j] = slash[i + j] = backSlash[i - j + N] = 1;
                TrackHelp (column, slash, backSlash, queens, i + 1, N, returnSize, returnColumnSizes, ReturnBuffer);
                column[j] = slash[i + j] = backSlash[i - j + N] = 0;
            }
        }
    }
}


/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
char *** solveNQueens(int n, int* returnSize, int** returnColumnSizes){
  int  *Col;
  int  *Queens;
  int  *Slash;
  int  *BackSlash;
  char  ***ReturnBuffer;

  Col       = (int *)calloc (n, sizeof (int));
  Queens    = (int *)calloc (n, sizeof (int));
  Slash     = (int *)calloc (2 * n, sizeof (int));
  BackSlash = (int *)calloc (2 * n, sizeof (int));

  ReturnBuffer = (char ***)calloc (400, sizeof (char**));
  *returnColumnSizes = (int *)calloc (400, sizeof (int));
  *returnSize = 0;

  TrackHelp (Col, Slash, BackSlash, queens, 0, n, returnSize, *returnColumnSizes, ReturnBuffer);

}


//
// Using dynamic programming algorithm to record the result to improve
// performance.
//
int main(void) {
    int column[9] = {0};        // Check the same colum is whether have queen
    int slash[2 * 9] = {0};     // Upper right to lower left is whether have queen.
    int backSlash[2 * 9] = {0}; // Upper left to lower right is whether have queen.
    int queens[9] = {0};

    backTrack(column, slash, backSlash, queens, 0, print);
    printf ("Total %d solutions....\n", Count);
    return 0;
}

