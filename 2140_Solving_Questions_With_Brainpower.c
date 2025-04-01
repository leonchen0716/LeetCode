#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>



void
PrintArray (long long *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %lld", matrix[Row]);
  }
  printf ("\n");
}

#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))
// 
// You are given a 0-indexed 2D integer array questions where questions[i] = [pointsi, brainpoweri].
// 
// The array describes the questions of an exam, where you have to process the questions in order 
// (i.e., starting from question 0) and make a decision whether to solve or skip each question. Solving 
// question i will earn you pointsi points but you will be unable to solve each of the next brainpoweri 
// questions. If you skip question i, you get to make the decision on the next question.
// 
// For example, given questions = [[3, 2], [4, 3], [4, 4], [2, 5]]:
// If question 0 is solved, you will earn 3 points but you will be unable to solve questions 1 and 2.
// If instead, question 0 is skipped and question 1 is solved, you will earn 4 points but you will be unable to solve questions 2 and 3.
// Return the maximum points you can earn for the exam.
// 
// Constraints:
// 
// 1 <= questions.length <= 10^5
// questions[i].length == 2
// 1 <= pointsi, brainpoweri <= 10^5
// 
long long mostPoints(int** questions, int questionsSize, int* questionsColSize) {
#if 0
  long long  *Dp;
  int        DpSize;
  int        Index;
  
  DpSize = 0;
  for (Index = 0; Index < questionsSize; Index++) {
    if (questions[Index][1] > DpSize) {
      DpSize = questions[Index][1];
    }
  }
  DpSize += questionsSize + 1;  
  Dp = calloc (DpSize, sizeof (long long));
  for (Index = questionsSize - 1; Index >= 0; Index--) {
    Dp[Index] = MAX (Dp[questions[Index][1] + Index + 1] + questions[Index][0], Dp[Index + 1]);      
  }
   
  return Dp[0];
#endif 
  //
  //  Runtime 1 ms      Beats  40.00%
  //  Memory  40.62 MB  Beats  60.00%     
  //
  long long  *Dp;
  int        Index;
  long long  Answer;
  long long  Max;
    
  Dp = calloc (questionsSize, sizeof (long long));
  
  Answer = 0;
  Max    = 0;
  for (Index = 0; Index < questionsSize; Index++) {
    Max = MAX (Dp[Index], Max);
    Dp[Index] = Max;
    Dp[Index] += questions[Index][0];
    if (Index + questions[Index][1] + 1 < questionsSize) {
      Dp[Index + questions[Index][1] + 1] = MAX (Dp[Index], Dp[Index + questions[Index][1] + 1]);
    }
    Answer = MAX(Dp[Index], Answer);
  }
   
  return Answer;  
}


int
main (
  void
  )
{
  long long  Result;
  int        Cols;
  int        Logs1[4][2] = {{3,2},{4,3}, {4,4}, {2,5}};
  int        Logs2[5][2] = {{1,1},{2,2}, {3,3}, {4,4}, {5,5}};
  int        **Logs;
  int        Index;
            

  //Example 1:
  //
  //Input: questions = [[3,2],[4,3],[4,4],[2,5]]
  //Output: 5
  //Explanation: The maximum points can be earned by solving questions 0 and 3.
  //- Solve question 0: Earn 3 points, will be unable to solve the next 2 questions
  //- Unable to solve questions 1 and 2
  //- Solve question 3: Earn 2 points
  //Total points earned: 3 + 2 = 5. There is no other way to earn 5 or more points.
  //Example 2:
  //
  //Input: questions = [[1,1],[2,2],[3,3],[4,4],[5,5]]
  //Output: 7
  //Explanation: The maximum points can be earned by solving questions 1 and 4.
  //- Skip question 0
  //- Solve question 1: Earn 2 points, will be unable to solve the next 2 questions
  //- Unable to solve questions 2 and 3
  //- Solve question 4: Earn 5 points
  //Total points earned: 2 + 5 = 7. There is no other way to earn 7 or more points.


  printf ("\n\n");

  Logs = malloc (4 * sizeof (int *));
  for (Index = 0; Index < 4; Index++) {
    Logs[Index] = malloc (2 * sizeof (int));
    memcpy (Logs[Index], Logs1[Index], sizeof (int) * 2);
  }
  Cols = 2;
  Result = mostPoints (Logs, 4,  &Cols);
  if (Result == 5) {
    printf ("The max point is %lld and result is passed.\n", Result);
  } else {
    printf ("The max point is 5, but it shows %lld. The result is failed.\n", Result);
  }

  printf ("\n\n");

  Logs = malloc (5 * sizeof (int *));
  for (Index = 0; Index < 5; Index++) {
    Logs[Index] = malloc (2 * sizeof (int));
    memcpy (Logs[Index], Logs2[Index], sizeof (int) * 2);
  }
  Cols = 2;
  Result = mostPoints (Logs, 5, &Cols);
  if (Result == 7) {
    printf ("The max point is %lld and result is passed.\n", Result);
  } else {
    printf ("The max point is 7, but  it shows %lld. The result is failed.\n", Result);
  }

  
  return 0;
}