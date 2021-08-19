#include <stdio.h>
//#include <stdbool.h>
#include <stdlib.h>

#include <stdio.h>


//#define N 9
//void backTrack(int*, int*, int*, int*, int, void (*)(int*));
//void print(int*);
//
//int Count = 0;
//
//void backTrack(int* column, int* slash, int* backSlash,
//               int* queens, int i, void (*take)(int*)) {
//    if(i >= N) {
//        take(queens);
//        Count++;
//    }
//    else {
//        int j;
//        for(j = 0; j < N; j++) {
//            if(isVisitable(i, j, column, slash, backSlash)) {
//                queens[i] = j;
//                column[j] = slash[i + j] = backSlash[i - j + N] = 1;
//                backTrack(column, slash, backSlash, queens, i + 1, take);
//                column[j] = slash[i + j] = backSlash[i - j + N] = 0;
//            }
//        }
//    }
//}
//
//int isVisitable(int i, int j, int* column, int* slash, int* backSlash) {
//   return !(column[j] || slash[i + j] || backSlash[i - j + N]);
//}
//
//void print(int* queens) {
//    int x, y;
//    for(y = 0; y < N; y++) {
//        for(x = 0; x < N; x++) {
//            printf(" %c", queens[y] == x ? 'Q' : '.');
//        }
//        printf("\n");
//    }
//    printf("\n");
//}
//
//
//void backTrack(int* column, int* slash, int* backSlash,
//               int* queens, int i, void (*take)(int*)) {
//    if(i >= N) {
//        take(queens);
//        Count++;
//    }
//    else {
//        int j;
//        for(j = 0; j < N; j++) {
//            if(isVisitable(i, j, column, slash, backSlash)) {
//                queens[i] = j;
//                column[j] = slash[i + j] = backSlash[i - j + N] = 1;
//                backTrack(column, slash, backSlash, queens, i + 1, take);
//                column[j] = slash[i + j] = backSlash[i - j + N] = 0;
//            }
//        }
//    }
//}

int isVisitable(int i, int j, int* column, int N, int* slash, int* backSlash) {
   return !(column[j] || slash[i + j] || backSlash[i - j + N]);
}

void TrackHelp (int* column, int* slash, int* backSlash,
               int* queens, int i, int N, int *Count) {
                
   if(i >= N) {
     (*Count)++;
   }
   else {
       int j;
       for(j = 0; j < N; j++) {
           if(isVisitable(i, j, column, N, slash, backSlash)) {
               queens[i] = j;
               column[j] = slash[i + j] = backSlash[i - j + N] = 1;
               TrackHelp (column, slash, backSlash, queens, i + 1, N, Count);
               column[j] = slash[i + j] = backSlash[i - j + N] = 0;
           }
       }
   }
}


int totalNQueens(int n){
  int  Col[9] = {0};
  int  Queens[9] = {0};
  int  Slash[2 * 9] = {0};
  int  BackSlash[2 * 9] = {0};
  int  Count;
  
  Count = 0;


  TrackHelp (Col, Slash, BackSlash, Queens, 0, n, &Count);

  return Count;
}


//
// Using dynamic programming algorithm to record the result to improve
// performance.
//
int main(void) {

  
  printf ("The count is %d\n", totalNQueens (8));   
}

