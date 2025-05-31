#include <stdio.h>
#include <stdLib.h>
#include <stdbool.h>

#include "uthash.h"


#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))
#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))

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

#if 0
void ValueToBoard (int Value, int *NewRow, int *NewCol, int n) {
  int   Row;
  bool  Even;
  int   Col;

  Row = (Value - 1) / n;
  Even = Row % 2 == 0 ? true : false;
  Row = n - Row - 1;

  Col = Value % n == 0 ? n - 1 : Value % n - 1;
  if (!Even) {
    Col = n - Col - 1;
  }
  *NewRow = Row;
  *NewCol = Col;
}

//
// You are given an n x n integer matrix board where the cells are labeled from 1 to n2 in a
// Boustrophedon style starting from the bottom left of the board (i.e. board[n - 1][0]) and
// alternating direction each row.
//
// You start on square 1 of the board. In each move, starting from square curr, do the following:
//
// Choose a destination square next with a label in the range [curr + 1, min(curr + 6, n2)].
// This choice simulates the result of a standard 6-sided die roll: i.e., there are always at most 6
//   destinations, regardless of the size of the board.
// If next has a snake or ladder, you must move to the destination of that snake or ladder. Otherwise,
//   you move to next.
// The game ends when you reach the square n2.
// A board square on row r and column c has a snake or ladder if board[r][c] != -1. The destination of
//   that snake or ladder is board[r][c]. Squares 1 and n2 are not the starting points of any snake or ladder.
//
// Note that you only take a snake or ladder at most once per dice roll. If the destination to a snake or
//   ladder is the start of another snake or ladder, you do not follow the subsequent snake or ladder.
//
// For example, suppose the board is [[-1,4],[-1,3]], and on the first move, your destination square is 2.
// You follow the ladder to square 3, but do not follow the subsequent ladder to 4.
// Return the least number of dice rolls required to reach the square n2. If it is not possible to reach the
// square, return -1.
//
// n == board.length == board[i].length
// 2 <= n <= 20
// board[i][j] is either -1 or in the range [1, n2].
// The squares labeled 1 and n2 are not the starting points of any snake or ladder.
//
// Runtime 0     ms    Beats 100.00%
// Memory  10.75 MB    Beats  29.03%
//
int snakesAndLadders(int** board, int boardSize, int* boardColSize) {
  int   *Record;
  int   TryTimes;
  int   TotalNum;
  int   *Queue;
  int   Current;
  int   Row;
  int   Col;
  int   Value;
  int   Front;
  int   Front2;
  int   Rare;
  int   Index;

  //
  // Using BFS to do this and Record array to record this address is visited or not.
  //
  TotalNum = boardSize * boardSize;
  Record = calloc (TotalNum + 1, sizeof(int *));
  Queue  = malloc (TotalNum * sizeof(int));
  Record[1] = 1;

  TryTimes = 0;
  Front = 0;
  Rare  = 0;
  Queue[Rare++] = 1;

  //
  // If Queue is empty, indicates cannot reach target.
  //
  while (Front < Rare) {
    TryTimes++;
    Front2 = Rare;
    //
    // Run out all of current data in queue for every try time.
    //
    while (Front < Front2) {
      Current = Queue[Front++];
      for (Index = 1; Index <= 6; Index++) {
        Value = Current + Index;
        //
        // Return target if we reach target.
        //
        if (Current + Index == TotalNum) {
          return TryTimes;
        }
        //
        // Becuase we always return directly if reaching target, we need check "> TotalNum" case.
        //
        ValueToBoard (Current + Index, &Row, &Col, boardSize);
        //
        // If it is sanke or ladder, need use them to go to other value.
        //
        if (board[Row][Col] != -1) {
          Value = board[Row][Col];
          if (Value == TotalNum) {
            return TryTimes;
          }
        }
        //
        // Only need do the value which is not visited.
        //
        if (Record[Value] != 0) {
          continue;
        }
        Record[Value] = 1;
        Queue[Rare++] = Value;
      }
    }
  }

  return -1;
}

#endif
void ValueToBoard (int Value, int *NewRow, int *NewCol, int n) {
  int   Row;
  bool  Even;
  int   Col;

  Row = (Value - 1) / n;
  Even = Row % 2 == 0 ? true : false;
  Row = n - Row - 1;

  Col = Value % n == 0 ? n - 1 : Value % n - 1;
  if (!Even) {
    Col = n - Col - 1;
  }
  *NewRow = Row;
  *NewCol = Col;
}

//
// You are given an n x n integer matrix board where the cells are labeled from 1 to n2 in a
// Boustrophedon style starting from the bottom left of the board (i.e. board[n - 1][0]) and
// alternating direction each row.
//
// You start on square 1 of the board. In each move, starting from square curr, do the following:
//
// Choose a destination square next with a label in the range [curr + 1, min(curr + 6, n2)].
// This choice simulates the result of a standard 6-sided die roll: i.e., there are always at most 6
//   destinations, regardless of the size of the board.
// If next has a snake or ladder, you must move to the destination of that snake or ladder. Otherwise,
//   you move to next.
// The game ends when you reach the square n2.
// A board square on row r and column c has a snake or ladder if board[r][c] != -1. The destination of
//   that snake or ladder is board[r][c]. Squares 1 and n2 are not the starting points of any snake or ladder.
//
// Note that you only take a snake or ladder at most once per dice roll. If the destination to a snake or
//   ladder is the start of another snake or ladder, you do not follow the subsequent snake or ladder.
//
// For example, suppose the board is [[-1,4],[-1,3]], and on the first move, your destination square is 2.
// You follow the ladder to square 3, but do not follow the subsequent ladder to 4.
// Return the least number of dice rolls required to reach the square n2. If it is not possible to reach the
// square, return -1.
//
// n == board.length == board[i].length
// 2 <= n <= 20
// board[i][j] is either -1 or in the range [1, n2].
// The squares labeled 1 and n2 are not the starting points of any snake or ladder.
//
// Runtime 0     ms    Beats 100.00%
// Memory  10.45 MB    Beats  58.06%
//
int snakesAndLadders(int** board, int boardSize, int* boardColSize) {
  int   *Record;
  int   *MyBoard;
  int   TotalNum;
  int   *Queue;
  int   Current;
  int   Row;
  int   Col;
  int   Value;
  int   Front;
  int   Rare;
  int   Index;
  int   Res;

  //
  // Using BFS to do this.
  // 1. Convert two-dimensions to array.
  // 2. Using Record to store the distance of every item. If not reachable, it is -1.
  //
  TotalNum = boardSize * boardSize;
  MyBoard = malloc ((TotalNum + 1) * sizeof(int));
  for (Index = 1; Index <= TotalNum; Index++) {
    ValueToBoard (Index, &Row, &Col, boardSize);
    MyBoard[Index] = board[Row][Col];
  }
  Record = malloc ((TotalNum + 1) * sizeof(int));
  for (Index = 1; Index <= TotalNum; Index++) {
    Record[Index] = -1;
  }
  Queue = malloc (TotalNum * sizeof(int));
  Record[1] = 0;

  Front = 0;
  Rare  = 0;
  Queue[Rare++] = 1;
  Res = -1;

  //
  // If Queue is empty, indicates cannot reach target.
  //
  while (Front < Rare && Res == -1) {
    Current = Queue[Front++];
    for (Index = 1; Index <= 6; Index++) {
      Value = Current + Index;
      //
      // Return target if we reach target.
      //
      if (Value == TotalNum) {
        Res = Record[Current] + 1;
        break;
      }
      //
      // If it is sanke or ladder, need use them to go to other value.
      //
      if (MyBoard[Value] != -1) {
        Value = MyBoard[Value];
        if (Value == TotalNum) {
          Res = Record[Current] + 1;
          break;
        }
      }
      //
      // Only need do the value which is not visited.
      //
      if (Record[Value] != -1) {
        continue;
      }
      Record[Value] = Record[Current] + 1;
      Queue[Rare++] = Value;
    }
  }
  free (MyBoard);
  free (Record);
  free (Queue);
  return Res;
}

void
main (
  void
  )
{
  int  board1[6][6] = {{-1,-1,-1,-1,-1,-1},{-1,-1,-1,-1,-1,-1},{-1,-1,-1,-1,-1,-1},{-1,35,-1,-1,13,-1},{-1,-1,-1,-1,-1,-1},{-1,15,-1,-1,-1,-1}};
  int  board2[2][2] = {{-1,-1},{-1,3}};
  int  board3[3][3] = {{-1,-1,-1},{-1,9,8}, {-1,8,9}};
  int  **board;
  int  Result;
  int  Index;
  int  Col;
  //
  // Example 1:
  //
  //
  // Input: board = [[-1,-1,-1,-1,-1,-1],[-1,-1,-1,-1,-1,-1],[-1,-1,-1,-1,-1,-1],[-1,35,-1,-1,13,-1],[-1,-1,-1,-1,-1,-1],[-1,15,-1,-1,-1,-1]]
  // Output: 4
  // Explanation:
  // In the beginning, you start at square 1 (at row 5, column 0).
  // You decide to move to square 2 and must take the ladder to square 15.
  // You then decide to move to square 17 and must take the snake to square 13.
  // You then decide to move to square 14 and must take the ladder to square 35.
  // You then decide to move to square 36, ending the game.
  // This is the lowest possible number of moves to reach the last square, so return 4.
  // Example 2:
  //
  // Input: board = [[-1,-1],[-1,3]]
  // Output: 1
  //
  board = malloc (6 * sizeof(int *));
  for (Index = 0; Index < 6; Index++) {
    board[Index] = malloc (6 * sizeof(int));
    memcpy (board[Index], board1[Index], 6 * sizeof(int));
  }

  Col = 6;
  Result = snakesAndLadders (board, 6, &Col);
  if (Result == 4) {
    printf ("The snakesAndLadders () is %d and the test result is passed\n", Result);
  } else {
    printf ("The expected snakesAndLadders () is %d  but it is %d. The test result is failed\n", 4, Result);
  }

  board = malloc (2 * sizeof(int *));
  for (Index = 0; Index < 2; Index++) {
    board[Index] = malloc (2 * sizeof(int));
    memcpy (board[Index], board2[Index], 2 * sizeof(int));
  }

  Col = 2;
  Result = snakesAndLadders (board, 2, &Col);
  if (Result == 1) {
    printf ("The snakesAndLadders () is %d and the test result is passed\n", Result);
  } else {
    printf ("The expected snakesAndLadders () is %d  but it is %d. The test result is failed\n", 1, Result);
  }

  board = malloc (3 * sizeof(int *));
  for (Index = 0; Index < 3; Index++) {
    board[Index] = malloc (3 * sizeof(int));
    memcpy (board[Index], board3[Index], 3 * sizeof(int));
  }

  Col = 3;
  Result = snakesAndLadders (board, 3, &Col);
  if (Result == 1) {
    printf ("The snakesAndLadders () is %d and the test result is passed\n", Result);
  } else {
    printf ("The expected snakesAndLadders () is %d  but it is %d. The test result is failed\n", 1, Result);
  }

}