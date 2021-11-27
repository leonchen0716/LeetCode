#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "uthash.h"


#if 0
bool CanCrossHelper(int* stones, int stonesSize, int Position, int Jump){
  int Index;
  int Diff;

  if (Position >=  stonesSize - 1) {
    return true;
  }

  for (Index = Position + 1; Index < stonesSize; Index++) {
     Diff = stones[Index] - stones[Position];
     if (Diff < Jump - 1) {
       continue;
     }
     if (Diff > Jump + 1) {
       return false;
     }
     if (CanCrossHelper (stones, stonesSize, Index, Diff)) {
       return true;
     }
  }
  return false;

}

//
// A frog is crossing a river. The river is divided into some number of
// units, and at each unit, there may or may not exist a stone. The frog can
// jump on a stone, but it must not jump into the water.
//
// Given a list of stones' positions (in units) in sorted ascending order,
// determine if the frog can cross the river by landing on the last stone.
// Initially, the frog is on the first stone and assumes the first jump
// must be 1 unit.
//
// If the frog's last jump was k units, its next jump must be either k - 1,
// k, or k + 1 units. The frog can only jump in the forward direction.
//
// TLE (Time Limit Exceed) : If not record the result.
//
bool canCross(int* stones, int stonesSize){
  return CanCrossHelper (stones, stonesSize, 0, 0);
}
#endif

#if 0
typedef struct {
  int            Id;
  bool           CanJump;
  UT_hash_handle hh;
} HASH_DATA;

HASH_DATA    *t;

HASH_DATA *FindValue (int Value) {
    HASH_DATA     *Data;
    HASH_FIND_INT(t, &Value, Data);
    return Data;
}


void UpdateValue (int Value, bool CanJump) {
  HASH_DATA *Data;

  Data = FindValue(Value);
  if(Data == NULL){
     Data = (HASH_DATA *)malloc (sizeof(HASH_DATA));
     Data->Id = Value;
     Data->CanJump = CanJump;
     HASH_ADD_INT(t, Id, Data);
  } else {
    Data->CanJump = CanJump;
  }
}

bool CanCrossHelper(int* stones, int stonesSize, int Position, int Jump, HASH_DATA *Record){
  int         Index;
  int         Diff;
  HASH_DATA   *Data;
  int         Key;

  Key = Position | Jump << 11;
  if (Position >=  stonesSize - 1) {
    return true;
  }
  Data = FindValue (Key);
  if (Data != NULL) {
    return Data->CanJump;
  }
  for (Index = Position + 1; Index < stonesSize; Index++) {
     Diff = stones[Index] - stones[Position];
     if (Diff < Jump - 1) {
       continue;
     }
     if (Diff > Jump + 1) {
       UpdateValue (Key, false);
       return false;
     }
     if (CanCrossHelper (stones, stonesSize, Index, Diff, Record)) {
       UpdateValue (Key, true);
       return true;

     }
  }
  UpdateValue (Key, false);
  return false;

}

//
// A frog is crossing a river. The river is divided into some number of
// units, and at each unit, there may or may not exist a stone. The frog can
// jump on a stone, but it must not jump into the water.
//
// Given a list of stones' positions (in units) in sorted ascending order,
// determine if the frog can cross the river by landing on the last stone.
// Initially, the frog is on the first stone and assumes the first jump
// must be 1 unit.
//
// If the frog's last jump was k units, its next jump must be either k - 1,
// k, or k + 1 units. The frog can only jump in the forward direction.
//
//
// Runtime: 36 ms
// Memory Usage: 14.6 MB
//
bool canCross(int* stones, int stonesSize){

  //
  // Using hash table to record the result to improve performance.
  //
  t = NULL;
  return CanCrossHelper (stones, stonesSize, 0, 0, t);
}
#endif


#if 0

bool CanCrossHelper(int* stones, int stonesSize, int Position, int Jump, char **Record){
  int         Index;
  int         Diff;

  if (Position >=  stonesSize - 1) {
    return true;
  }

  if (Record[Position][Jump] != -1) {
    return Record[Position][Jump];
  }
  for (Index = Position + 1; Index < stonesSize; Index++) {
     Diff = stones[Index] - stones[Position];
     if (Diff < Jump - 1) {
       continue;
     }
     if (Diff > Jump + 1) {
       return Record[Position][Jump] = false;
     }
     if (CanCrossHelper (stones, stonesSize, Index, Diff, Record)) {
       return Record[Position][Jump] = true;

     }
  }
  return Record[Position][Jump] = false;

}

//
// A frog is crossing a river. The river is divided into some number of
// units, and at each unit, there may or may not exist a stone. The frog can
// jump on a stone, but it must not jump into the water.
//
// Given a list of stones' positions (in units) in sorted ascending order,
// determine if the frog can cross the river by landing on the last stone.
// Initially, the frog is on the first stone and assumes the first jump
// must be 1 unit.
//
// If the frog's last jump was k units, its next jump must be either k - 1,
// k, or k + 1 units. The frog can only jump in the forward direction.
//
//
// Runtime: 65 ms
// Memory Usage: 117.3 MB
//
bool canCross(int* stones, int stonesSize){
  char  **Record;
  int   Position;
  int   MaxJump;
  bool   Result;

  Record = malloc (stonesSize * sizeof (char *));
  MaxJump = stonesSize;
  for (Position = 0; Position < stonesSize; Position++) {
    Record[Position] = malloc (MaxJump);
    memset (Record[Position], -1, MaxJump);
  }
  //
  // It is possible to not use hash table. Instead of using array or
  // two dimensional array to record the result to improve performance?
  //
  //
  Result = CanCrossHelper (stones, stonesSize, 0, 0, Record);
  for (Position = 0; Position < stonesSize; Position++) {
    free (Record[Position]);
  }
  free (Record);
  return Result;
}
#endif
#if 1
//
// A frog is crossing a river. The river is divided into some number of
// units, and at each unit, there may or may not exist a stone. The frog can
// jump on a stone, but it must not jump into the water.
//
// Given a list of stones' positions (in units) in sorted ascending order,
// determine if the frog can cross the river by landing on the last stone.
// Initially, the frog is on the first stone and assumes the first jump
// must be 1 unit.
//
// If the frog's last jump was k units, its next jump must be either k - 1,
// k, or k + 1 units. The frog can only jump in the forward direction.
//
//
// Runtime: 170 ms
// Memory Usage: 62.4 MB
//
bool canCross(int* stones, int stonesSize){
  int   Start;
  int   Last;
  bool  **Dp;
  int   Index;
  int   Diff;
  //                +----+    +----+        +----+     +----+
  //stone:          | S1 |    | S2 |        | S3 |     | S4 |
  //            ____|____|____|____|________|____|_____|____|____________
  //           ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
  //position:"         0         1             3          5             "
  //
  //jump size:         1     [0, 1, 2]     [1, 2, 3]
  //
  //// Suppose we want to know if the frog can reach stone 2 (S2),
  //// and we know the frog must come from S1,
  //// dist(S1->S2) = 1 - 0 = 1, and we already know the frog is able to make a jump of size 1 at S1.
  //// Hence, the frog is able to reach S2, and the next jump would be 0, 1 or 2 units.
  //
  //
  //// Then, we want to know if the frog can reach stone 3 (S3),
  //// we know the frog must be at either S1 or S2 before reaching S3,
  //
  //// If the frog comes from S1, then
  //// we know dist(S1->S3) = 3 - 0 = 3, and we know frog couldn't make a jump of size 3 at S1.
  //// So it is not possible the frog can jump from S1 to S3.
  //
  //// If the frog comes from S2, then
  //// we know dist(S2->S3) = 3 - 1 = 2, and we know frog could make a jump of size 2 at S2.
  //// Hence, the frog is able to reach S3, and the next jump would be 1, 2 or 3 units.
  //
  //// If we repeat doing this for the rest stones, we'll end with something like below:
  //Exapme 1:
  //
  //index:        0   1   2   3   4   5   6   7
  //            +---+---+---+---+---+---+---+---+
  //stone pos:  | 0 | 1 | 3 | 5 | 6 | 8 | 12| 17|
  //            +---+---+---+---+---+---+---+---+
  //k:          | 1 | 0 | 1 | 1 | 0 | 1 | 3 | 5 |
  //            |   | 1 | 2 | 2 | 1 | 2 | 4 | 6 |
  //            |   | 2 | 3 | 3 | 2 | 3 | 5 | 7 |
  //            |   |   |   |   | 3 | 4 |   |   |
  //            |   |   |   |   | 4 |   |   |   |
  //            |   |   |   |   |   |   |   |   |
  //
  //// Sub-problem and state:
  //let dp(i) denote a set containing all next jump size at stone i
  //
  //// Recurrence relation:
  //for any j < i,
  //dist = stones[i] - stones[j];
  //if dist is in dp(j):
  //    put dist - 1, dist, dist + 1 into dp(i).
  //
  //// Now lets make this approach more efficient.
  //// BECAUSE
  //// 1. The number of stones is ≥ 2 and is < 1,100.
  //// 2. The frog is on the first stone and assume the first jump must be 1 unit.
  //// 3. If the frog's last jump was k units, then its next jump must be either k - 1, k, or k + 1 units,
  //
  //// The maximum jump size the frog can make at each stone if possible is shown as followings:
  //// stone:      0, 1, 2, 3, 4, 5
  //// jump size:  1, 2, 3, 4, 5, 6 (suppose frog made jump with size k + 1 at each stone)
  //
  //// So instead of creating a HashSet for lookup for each stone,
  //// we can create a boolean array with size of N + 1 (N is the number of stones),
  //// Like in the given example, at stone 2 the next jump could be 1, 2, 3,
  //// we can use a bool array to represent this like
  //// index:    0  1  2  3  4  5  6  7  ...
  ////          [0, 1, 1, 1, 0, 0, 0, 0, ...]
  //// index is jump size, boolean value represents if the frog can make this jump.
  //
  //// Then, the 2D array will be something like below.
  //
  //index:        0   1   2   3   4   5   6   7
  //            +---+---+---+---+---+---+---+---+
  //stone pos:  | 0 | 1 | 3 | 5 | 6 | 8 | 12| 17|
  //            +---+---+---+---+---+---+---+---+
  //k:        0 | 0 | 1 | 0 | 0 | 1 | 0 | 0 | 0 |
  //          1 | 1 | 1 | 1 | 1 | 1 | 1 | 0 | 0 |
  //          2 | 0 | 1 | 1 | 1 | 1 | 1 | 0 | 0 |
  //          3 | 0 | 0 | 1 | 1 | 1 | 1 | 1 | 0 |
  //          4 | 0 | 0 | 0 | 0 | 1 | 1 | 1 | 0 |
  //          5 | 0 | 0 | 0 | 0 | 0 | 0 | 1 | 1 |
  //          6 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 |
  //          7 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1 |
  //
  //// Sub-problem and state:
  //let dp[i][j] denote at stone i, the frog can or cannot make jump of size j
  //
  //// Recurrence relation:
  //for any j < i,
  //dist = stones[i] - stones[j];
  //if dp[j][dist]:
  //    dp[i][dist - 1] = ture
  //    dp[i][dist] = ture
  //    dp[i][dist + 1] = ture
  //
  // refer https://leetcode.com/problems/frog-jump/discuss/193816/Concise-and-fast-DP-solution-using-2D-array-instead-of-HashMap-with-text-and-video-explanation.
  //
  Dp = malloc (stonesSize * sizeof (bool *));
  for (Index = 0; Index < stonesSize; Index++) {
    Dp[Index] = calloc (stonesSize + 1, sizeof (bool));
  }
  Dp[0][1] = true;

  for (Last = 1; Last < stonesSize; ++Last){
    for(Start = 0; Start < Last; Start++){
      Diff = stones[Last] - stones[Start];
      if(Diff < 0 || Diff > stonesSize || !Dp[Start][Diff]) {
        continue;
      }
      Dp[Last][Diff] = true;
      if(Diff - 1 >= 0) {
        Dp[Last][Diff - 1] = true;
      }
      if(Diff + 1 <= stonesSize) {
        Dp[Last][Diff + 1] = true;
      }
      if(Last == stonesSize - 1) {
        return true;
      }
    }
  }
  for (Index = 0; Index < stonesSize; Index++) {
    free (Dp[Index]);
  }
  free (Dp);
  return false;
}
#endif
//
// Compare with hash table version, two dimensional array version and Dp solution.
//
// Hash table version:
// Runtime: 36 ms
// Memory Usage: 14.6 MB
//
// two dimensional array version:
// Runtime: 45 ms
// Memory Usage: 62.7 MB
//
// Dp solution.
// Runtime: 170 ms
// Memory Usage: 62.4 MB
//
// The hash table version is faster and the space consuming is smaller.
// Thought:
// In two dimensional array version, there are many space needn't be uses
// but we still need reserve it (space consume part) and also need initialize it
// to -1
//

//
// Example 1:
//
// Input: stones = [0,1,3,5,6,8,12,17]
// Output: true
// Explanation: The frog can jump to the last stone by jumping 1 unit to the 2nd stone,
//   then 2 units to the 3rd stone, then 2 units to the 4th stone, then 3 units to the 6th
//   stone, 4 units to the 7th stone, and 5 units to the 8th stone.
// Example 2:
//
// Input: stones = [0,1,2,3,4,8,9,11]
// Output: false
// Explanation: There is no way to jump to the last stone as the gap between the 5th and
// 6th stone is too large.
//
void
main (
  void
  )
{
  int  Stones1[8] = {0,1,3,5,6,8,12,17};
  int  Stones2[8] = {0,1,2,3,4,8,9,11};
  int  Stones3[6] = {0,1,2,4,7,8};

  int  Stones4[] = {0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,91,92,93,94,95,96,97,98,99,100,101,102,103,104,105,106,107,108,109,110,111,112,113,114,115,116,117,118,119,120,121,122,123,124,125,126,127,128,129,130,131,132,133,134,135,136,137,138,139,140,141,142,143,144,145,146,147,148,149,150,151,152,153,154,155,156,157,158,159,160,161,162,163,164,165,166,167,168,169,170,171,172,173,174,175,176,177,178,179,180,181,182,183,184,185,186,187,188,189,190,191,192,193,194,195,196,197,198,199,200,201,202,203,204,205,206,207,208,209,210,211,212,213,214,215,216,217,218,219,220,221,222,223,224,225,226,227,228,229,230,231,232,233,234,235,236,237,238,239,240,241,242,243,244,245,246,247,248,249,250,251,252,253,254,255,256,257,258,259,260,261,262,263,264,265,266,267,268,269,270,271,272,273,274,275,276,277,278,279,280,281,282,283,284,285,286,287,288,289,290,291,292,293,294,295,296,297,298,299,300,301,302,303,304,305,306,307,308,309,310,311,312,313,314,315,316,317,318,319,320,321,322,323,324,325,326,327,328,329,330,331,332,333,334,335,336,337,338,339,340,341,342,343,344,345,346,347,348,349,350,351,352,353,354,355,356,357,358,359,360,361,362,363,364,365,366,367,368,369,370,371,372,373,374,375,376,377,378,379,380,381,382,383,384,385,386,387,388,389,390,391,392,393,394,395,396,397,398,399,400,401,402,403,404,405,406,407,408,409,410,411,412,413,414,415,416,417,418,419,420,421,422,423,424,425,426,427,428,429,430,431,432,433,434,435,436,437,438,439,440,441,442,443,444,445,446,447,448,449,450,451,452,453,454,455,456,457,458,459,460,461,462,463,464,465,466,467,468,469,470,471,472,473,474,475,476,477,478,479,480,481,482,483,484,485,486,487,488,489,490,491,492,493,494,495,496,497,498,499,500,501,502,503,504,505,506,507,508,509,510,511,512,513,514,515,516,517,518,519,520,521,522,523,524,525,526,527,528,529,530,531,532,533,534,535,536,537,538,539,540,541,542,543,544,545,546,547,548,549,550,551,552,553,554,555,556,557,558,559,560,561,562,563,564,565,566,567,568,569,570,571,572,573,574,575,576,577,578,579,580,581,582,583,584,585,586,587,588,589,590,591,592,593,594,595,596,597,598,599,600,601,602,603,604,605,606,607,608,609,610,611,612,613,614,615,616,617,618,619,620,621,622,623,624,625,626,627,628,629,630,631,632,633,634,635,636,637,638,639,640,641,642,643,644,645,646,647,648,649,650,651,652,653,654,655,656,657,658,659,660,661,662,663,664,665,666,667,668,669,670,671,672,673,674,675,676,677,678,679,680,681,682,683,684,685,686,687,688,689,690,691,692,693,694,695,696,697,698,699,700,701,702,703,704,705,706,707,708,709,710,711,712,713,714,715,716,717,718,719,720,721,722,723,724,725,726,727,728,729,730,731,732,733,734,735,736,737,738,739,740,741,742,743,744,745,746,747,748,749,750,751,752,753,754,755,756,757,758,759,760,761,762,763,764,765,766,767,768,769,770,771,772,773,774,775,776,777,778,779,780,781,782,783,784,785,786,787,788,789,790,791,792,793,794,795,796,797,798,799,800,801,802,803,804,805,806,807,808,809,810,811,812,813,814,815,816,817,818,819,820,821,822,823,824,825,826,827,828,829,830,831,832,833,834,835,836,837,838,839,840,841,842,843,844,845,846,847,848,849,850,851,852,853,854,855,856,857,858,859,860,861,862,863,864,865,866,867,868,869,870,871,872,873,874,875,876,877,878,879,880,881,882,883,884,885,886,887,888,889,890,891,892,893,894,895,896,897,898,899,900,901,902,903,904,905,906,907,908,909,910,911,912,913,914,915,916,917,918,919,920,921,922,923,924,925,926,927,928,929,930,931,932,933,934,935,936,937,938,939,940,941,942,943,944,945,946,947,948,949,950,951,952,953,954,955,956,957,958,959,960,961,962,963,964,965,966,967,968,969,970,971,972,973,974,975,976,977,978,979,980,981,982,983,984,985,986,987,988,989,990,991,992,993,994,995,996,997,998,1035};

  printf ("canCross ? %d\n", canCross (Stones1, 8));
  printf ("canCross ? %d\n", canCross (Stones2, 8));
  printf ("canCross ? %d\n", canCross (Stones3, 6));
  printf ("canCross ? %d\n", canCross (Stones3, 5));
  printf ("canCross ? %d\n", canCross (Stones4, sizeof (Stones4) / sizeof (int)));
}