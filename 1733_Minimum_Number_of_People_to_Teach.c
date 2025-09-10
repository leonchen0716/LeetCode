#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

PrintTwoDimensionalArray (int ** matrix, int matrixSize, int matrixColSize) {

  int Row;
  int Col;

  printf ("\n");
  for (Row = 0; Row < matrixSize; Row++) {
    for (Col = 0; Col < matrixColSize; Col++) {
       printf ("  %3d", matrix [Row][Col]);
    }
    printf ("\n");
  }
  printf ("\n");

}

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}


//
// On a social network consisting of m users and some friendships between users, two users can communicate with each other if they know a common language.
//
// You are given an integer n, an array languages, and an array friendships where:
//
// There are n languages numbered 1 through n,
// languages[i] is the set of languages the ith user knows, and
// friendships[i] = [ui, vi] denotes a friendship between the users ui and vi.
// You can choose one language and teach it to some users so that all friends can communicate with each other. Return the minimum number of users you need to teach.
//
// Note that friendships are not transitive, meaning if x is a friend of y and y is a friend of z, this doesn't guarantee that x is a friend of z.
//
// Constraints:
//
// 2 <= n <= 500
// languages.length == m
// 1 <= m <= 500
// 1 <= languages[i].length <= n
// 1 <= languages[i][j] <= n
// 1 <= ui < vi <= languages.length
// 1 <= friendships.length <= 500
// All tuples (ui, vi) are unique
// languages[i] contains only unique values
//
// Runtime  16    ms  Beats  100.00%
// Memory   33.50 MB  Beats  100.00%
//
//
int minimumTeachings(int n, int** languages, int languagesSize, int* languagesColSize, int** friendships, int friendshipsSize, int* friendshipsColSize) {
  int   *FriendRecord;
  int   **Record;
  int   MaxLang;
  bool  CanCommunicate;
  int   FriendCnt;
  int   Cnt;

  //
  // To speed up the search result, using mapping table to do this.
  //
  //
  // Record teh friend need to be taught.
  //
  FriendRecord = calloc (languagesSize + 1, sizeof (int));
  //
  // Record the know language for every person.
  //
  Record = malloc ((languagesSize + 1) * sizeof (int *));
  for (int i = 0; i < languagesSize + 1; i++) {
    Record[i] = calloc (n + 1, sizeof (int));
  }
  for (int i = 0; i < languagesSize; i++) {
    for (int j = 0; j < languagesColSize[i]; j++) {
      Record[i + 1][languages[i][j]] = 1;
    }
  }

  //
  // Record all of the person cannot communicate.
  // it means that we need teach language to some of them.
  //
  for (int i = 0; i < friendshipsSize; i++) {
    int v = friendships[i][0];
    int u = friendships[i][1];
    CanCommunicate = false;
    for (int j = 1; j <= n; j++) {
      if (Record[u][j] == 1 &&  Record[v][j] == 1) {
        CanCommunicate = true;
        break;
      }
    }
    if (CanCommunicate) {
      continue;
    }
    FriendRecord[u] = 1;
    FriendRecord[v] = 1;
  }

  //
  // Calcualte the count of these person.
  //
  FriendCnt = 0;
  for (int i = 1; i <= languagesSize; i ++) {
    if (FriendRecord[i] == 1) {
      FriendCnt++;
    }
  }
  //
  // Find the language most understood in these canot communicate people and record the number of people
  //
  MaxLang = 0;
  for (int i = 1; i <= n; i++) {
    Cnt = 0;
    for (int j = 1; j <= languagesSize; j++) {
      if (FriendRecord[j] == 1 && Record[j][i] == 1) {
        Cnt++;
      }
    }
    if (Cnt > MaxLang) {
      MaxLang = Cnt;
    }
  }

  //
  // Free resource.
  //
  for (int i = 0; i < languagesSize + 1; i++) {
    free (Record[i]);
  }
  free (Record);
  free (FriendRecord);
  return FriendCnt - MaxLang;
}

int
main (
  void
  )
{
  int  Result;
  int  *LangCol;
  int  FriendCol;
  int  **Langs1;
  int  **FriendShips1;
  int  FriendShips1x[3][2] = {{1,2}, {1,3}, {2,3}};
  int  **Langs2;
  int  **FriendShips2;
  int  FriendShips2x[4][2] = {{1,4}, {1,2}, {3,4}, {2,3}};
  //
  // Example 1:
  //
  // Input: n = 2, languages = [[1],[2],[1,2]], friendships = [[1,2],[1,3],[2,3]]
  // Output: 1
  // Explanation: You can either teach user 1 the second language or user 2 the first language.
  // Example 2:
  //
  // Input: n = 3, languages = [[2],[1,3],[1,2],[3]], friendships = [[1,4],[1,2],[3,4],[2,3]]
  // Output: 2
  // Explanation: Teach the third language to users 1 and 3, yielding two users to teach.
  //
  printf ("\n\n");

  Langs1       = malloc (3 * sizeof (int *));
  LangCol      = malloc (3 * sizeof (int));
  Langs1[0]    = malloc (1 * sizeof (int));
  Langs1[0][0] = 1;
  LangCol[0]   = 1;
  Langs1[1]    = malloc (1 * sizeof (int));
  Langs1[1][0] = 2;
  LangCol[1]   = 1;
  Langs1[2]    = malloc (2 * sizeof (int));
  Langs1[2][0] = 1;
  Langs1[2][1] = 2;
  LangCol[2]   = 2;


  FriendShips1 = malloc (3 * sizeof (int *));
  FriendCol    = 2;
  for (int i = 0; i < 3; i++) {
    FriendShips1[i] = malloc (2 * sizeof (int));
    memcpy (FriendShips1[i],  FriendShips1x[i], FriendCol * sizeof (int));
  }
  Result = minimumTeachings (2, Langs1, 3, LangCol, FriendShips1, 3, &FriendCol);
  if (Result  == 1) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 1, Result);
  }

  Langs2       = malloc (4 * sizeof (int *));
  LangCol      = malloc (4 * sizeof (int));
  Langs2[0]    = malloc (1 * sizeof (int));
  Langs2[0][0] = 2;
  LangCol[0]   = 1;
  Langs2[1]    = malloc (2 * sizeof (int));
  Langs2[1][0] = 1;
  Langs2[1][1] = 3;
  LangCol[1]   = 2;
  Langs2[2]    = malloc (2 * sizeof (int));
  Langs2[2][0] = 1;
  Langs2[2][1] = 2;
  LangCol[2]   = 2;
  Langs2[3]    = malloc (1 * sizeof (int));
  Langs2[3][0] = 3;
  LangCol[3]   = 1;

  FriendShips2 = malloc (4 * sizeof (int *));
  FriendCol    = 2;
  for (int i = 0; i < 4; i++) {
    FriendShips2[i] = malloc (2 * sizeof (int));
    memcpy (FriendShips2[i],  FriendShips2x[i], FriendCol * sizeof (int));
  }

  Result = minimumTeachings (3, Langs2, 4, LangCol, FriendShips2, 4, &FriendCol);
  if (Result  == 2) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 2, Result);
  }
  return 0;
}