#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

//int StrToInt (char *Str) {
//  int  Base;
//  int  Value;
//  int  Total;
//
//  Total = 0;;
//  Base  = 1;
//  while (*Str != 0) {
//    if (*Str <= '9') {
//      Total += (*Str - '0' + 1) * Base;
//    } else {
//      Total += (*Str - 'a' + 11) * Base;
//    }
//    printf ("Total is %d\n", Total);
//    Base *= 37;
//    Str++;
//  }
//  return Total;
//}


PrintTwoDimensionalArray (char *** matrix, int matrixSize, int matrixColSize) {

  int Row;
  int Col;

  printf ("\n");
  for (Row = 0; Row < matrixSize; Row++) {
    for (Col = 0; Col < matrixColSize; Col++) {
       printf ("  %s", matrix [Row][Col]);
    }
    printf ("\n");
  }
  printf ("\n");

}

void
PrintDoubleValueArray (double *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %f", matrix[Row]);
  }
  printf ("\n");
}

typedef struct hashT       HASH;
typedef struct hashInfo    HASH_INFO;

struct hashInfo {
	int Index;
	char Str[10];
};

struct hashT {
	int       Size;
	HASH_INFO **Arr;
};

int HashFunction (HASH *Obj, char *Str)
{
	long long  Hash;

	Hash = 5381;
	while (*Str) {
		Hash = 33 * Hash ^ (unsigned char) *Str++;
	}
	return Hash % Obj->Size;
}

HASH* CreateHash (int Size)
{
	HASH       *Obj;
	int        Index;
	HASH_INFO  *HashInfo;

	Obj = malloc (sizeof(HASH));
	Obj->Size = Size;
	Obj->Arr = malloc (sizeof(HASH_INFO) * (Size));
	for (Index = 0; Index < Size; Index++) {
		HashInfo = calloc (1, sizeof(HASH_INFO));
		HashInfo->Index = -1;
		Obj->Arr[Index] = HashInfo;
	}
	return Obj;
}

int AddHash (HASH *ht, char *Key, int Val)
{
	int Index;

	Index = HashFunction (ht, Key);
	while (ht->Arr[Index]->Index != -1) {
		Index++;
		Index %= ht->Size;
	}
	ht->Arr[Index]->Index = Val;
	strcpy(ht->Arr[Index]->Str, Key);
	return Val;
}

int FindHash(HASH *ht, char *Key)
{
	int Index;

	Index = HashFunction (ht, Key);
	while (ht->Arr[Index]->Index != -1) {
		if (!strcmp(ht->Arr[Index]->Str, Key)) {
			return ht->Arr[Index]->Index;
		}
		Index++;
		Index %= ht->Size;
	}
	return -1;
}

void ReleaseHash(HASH *ht)
{
	for (int i = 0; i < ht->Size; i++)
	{
		free(ht->Arr[i]);
	}
	free(ht->Arr);
	free(ht);
}

bool DFS(double **Data, int Size, char *Visisted, int Head, int Tail, double *Res)
{
  int  Index;

	for (int Index = 0; Index < Size; Index++) {
		if (Data[Head][Index] < 0 || Visisted[Index]) {
			continue;
		}
		if (Index == Tail) {
			*Res *= Data[Head][Index];
			return true;
		}

		Visisted[Head] = 1;
		if (DFS(Data, Size, Visisted, Index, Tail, Res)) {
			*Res *= Data[Head][Index];
			return true;
		}
		Visisted[Head] = 0;
	}

	return false;
}

//
// You are given an array of variable pairs equations and an array of real numbers values,
// where equations[i] = [Ai, Bi] and values[i] represent the equation Ai / Bi = values[i].
// Each Ai or Bi is a string that represents a single variable.
//
// You are also given some queries, where queries[j] = [Cj, Dj] represents the jth query where you must
// find the answer for Cj / Dj = ?.
//
// Return the answers to all queries. If a single answer cannot be determined, return -1.0.
//
// Note: The input is always valid. You may assume that evaluating the queries will not result in division by
// zero and that there is no contradiction.
//
// Runtime: 5 ms
// Memory Usage: 6.4 MB
//
double* calcEquation(char *** equations, int equationsSize, int* equationsColSize, double* values, int valuesSize, char *** queries, int queriesSize, int* queriesColSize, int* returnSize)
{
  double   **Data;
  HASH     *Hash;
  int      Index;
  int      Index2;
  int      UsedSize;
  int      Src;
  int      Dst;
  double   *ReturnBuffer;
  char     *Visited;
  int      Head;
  int      Tail;
  double   Result;

	Hash= CreateHash (equationsSize > queriesSize ? equationsSize*2 : queriesSize*2);
	Data = malloc(sizeof (double *) * equationsSize * 2);

  //
  // Initial value
  //
	for (Index = 0; Index < equationsSize * 2; Index++) {
		Data[Index] = malloc(sizeof(double)*equationsSize*2);
	}
	for (Index = 0; Index < equationsSize*2; Index++) {
		for (Index2 = 0; Index2 < equationsSize*2; Index2++) {
			Data[Index][Index2] = -1.0;
		}
	}
  //
  // Create Graph. This is direction Graph so need add both of two directions.
  //
	UsedSize = 0;
	for (Index = 0; Index < equationsSize; Index++) {
		Src = FindHash(Hash, equations[Index][0]);
		Dst = FindHash(Hash, equations[Index][1]);
		if (Src == -1) {
			Src = AddHash(Hash, equations[Index][0], UsedSize);
			UsedSize++;
		}
		if (Dst == -1) {
			Dst = AddHash(Hash, equations[Index][1], UsedSize);
			UsedSize++;
		}
		Data[Src][Dst] = values[Index];
		Data[Dst][Src] = 1 / values[Index];
	}

  //
  // Using DFS to find result.
  // Checking the result is whether existing before calling DFS function.
  //
	ReturnBuffer = malloc (sizeof(double) * queriesSize);
	Visited = calloc(equationsSize * 2, sizeof(char));
	for (Index = 0; Index < queriesSize; Index++) {
		Head = FindHash(Hash, queries[Index][0]);
		Tail = FindHash(Hash, queries[Index][1]);
		Result = 1;
		if (Head == -1 || Tail == -1) {
			ReturnBuffer[Index] = -1.0;
		} else if (Head == Tail) {
			ReturnBuffer[Index] = 1.0;
		} else if (DFS(Data, UsedSize, Visited, Head, Tail, &Result)) {
			ReturnBuffer[Index] = Result;
		} else {
			ReturnBuffer[Index] = -1;
		}
		memset(Visited, 0, sizeof(char) * equationsSize * 2);
	}
	*returnSize = queriesSize;
	for (int Index = 0; Index < equationsSize*2; Index++) {
		free(Data[Index]);
	}
	free(Data);
	ReleaseHash(Hash);
	return ReturnBuffer;
}

//
// Example 1:
//
// Input: equations = [["a","b"],["b","c"]], values = [2.0,3.0], queries = [["a","c"],["b","a"],["a","e"],["a","a"],["x","x"]]
// Output: [6.00000,0.50000,-1.00000,1.00000,-1.00000]
// Explanation:
// Given: a / b = 2.0, b / c = 3.0
// queries are: a / c = ?, b / a = ?, a / e = ?, a / a = ?, x / x = ?
// return: [6.0, 0.5, -1.0, 1.0, -1.0 ]
// Example 2:
//
// Input: equations = [["a","b"],["b","c"],["bc","cd"]], values = [1.5,2.5,5.0], queries = [["a","c"],["c","b"],["bc","cd"],["cd","bc"]]
// Output: [3.75000,0.40000,5.00000,0.20000]
// Example 3:
//
// Input: equations = [["a","b"]], values = [0.5], queries = [["a","b"],["b","a"],["a","c"],["x","y"]]
// Output: [0.50000,2.00000,-1.00000,-1.00000]
//
void
main (
  void
  )
{
  double  Value1[2] = {2.0, 3.0};
  char    *Equations1Temp[2][2] = {{"a","b"},{"b","c"}};
  char    *Queries1Temp[5][2] = {{"a","c"},{"b","a"},{"a","e"},{"a","a"},{"x","x"}};
  char    ***Equations1;
  char    ***Queries1;
  double  *RetBuffer;
  int     RetSize;
  int     Index;
  int     EquColSize;
  int     QueriseColSize;


  Equations1 = (char ***)malloc (2 * sizeof (char **));
  for (Index = 0; Index < 2; Index++) {
    Equations1[Index] = (char **)malloc (2 * sizeof (char *));
    memcpy (Equations1[Index], Equations1Temp[Index], sizeof (char *) * 2);
  }

  Queries1 = (char ***)malloc (5 * sizeof (char **));
  for (Index = 0; Index < 5; Index++) {
    Queries1[Index] = (char **)malloc (2 * sizeof (char *));
    memcpy (Queries1[Index], Queries1Temp[Index], sizeof (char *) * 2);
  }
  EquColSize     = 2;
  QueriseColSize = 2;
  RetBuffer = calcEquation (Equations1, 2, &EquColSize, Value1, 2, Queries1, 5, &QueriseColSize, &RetSize);
  PrintDoubleValueArray (RetBuffer, RetSize);
}



