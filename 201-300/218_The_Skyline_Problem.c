#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}

typedef struct {
  int  Index;
  int  Hight;
} DATA;

typedef struct _LIST_NODE LIST_NODE;

struct _LIST_NODE {
  int              Hight;
  LIST_NODE        *Next;
};

int cmp(const void *a, const void *b)
{
  DATA  *A;
  DATA  *B;

  A = (DATA *)a;
  B = (DATA *)b;
  if (A->Index == B->Index) {
    return A->Hight - B->Hight;
  }
  return A->Index - B->Index;
}

#if 0

int AddBuildInfo (int *Record, int Hight, int RecordLen) {
  int    Index;

  for (Index = RecordLen; Index > 0; Index--) {
    if (Record[Index - 1] >= Hight) {
      break;
    }
    Record[Index] =  Record[Index - 1];
  }
  Record[Index] = Hight;
  return RecordLen + 1;
}


int RemoveBuildInfo (int *Record, int Hight, int RecordLen) {
  int    Index;

  for (Index = 0; Index < RecordLen; Index++) {
    if (Record[Index] == Hight) {
      Index++;
      break;
    }
  }
  for (;Index < RecordLen; Index++) {
    Record[Index - 1] =  Record[Index];
  }
  return RecordLen - 1;
}

//
// A city's skyline is the outer contour of the silhouette formed by all the buildings in that
// city when viewed from a distance. Given the locations and heights of all the buildings,
// return the skyline formed by these buildings collectively.
//
// The geometric information of each building is given in the array buildings where
// buildings[i] = [lefti, righti, heighti]:
//
// lefti is the x coordinate of the left edge of the ith building.
// righti is the x coordinate of the right edge of the ith building.
// heighti is the height of the ith building.
// You may assume all buildings are perfect rectangles grounded on an absolutely flat surface
// at height 0.
//
// The skyline should be represented as a list of "key points" sorted by their x-coordinate in the
// form [[x1,y1],[x2,y2],...]. Each key point is the left endpoint of some horizontal segment in
// the skyline except the last point in the list, which always has a y-coordinate 0 and is used to
// mark the skyline's termination where the rightmost building ends. Any ground between the leftmost
// and rightmost buildings should be part of the skyline's contour.
//
// Note: There must be no consecutive horizontal lines of equal height in the output skyline. For
// instance, [...,[2 3],[4 5],[7 5],[11 5],[12 7],...] is not acceptable; the three lines of height
// 5 should be merged into one in the final output as such: [...,[2 3],[4 5],[12 7],...]
//
// Input: buildings = [[2,9,10],[3,7,15],[5,12,12],[15,20,10],[19,24,8]]
// Output: [[2,10],[3,15],[7,12],[12,0],[15,10],[20,8],[24,0]]
//
// Input: buildings = [[0,2,3],[2,5,3]]
// Output: [[0,3],[5,0]]
//
// Runtime: 88 ms
// Memory Usage: 10.3 MB
//
//
// Another mehtod is using merge sort. convert the building info to return info while split to one item.
// merge all of teh return info in merge than the final result is the answer.
//
// TODO: Can use this method to implement solution if I have time.
//
int** getSkyline(int** buildings, int buildingsSize, int* buildingsColSize, int* returnSize, int** returnColumnSizes){
  int    **ReturnBuffer;
  DATA   *BuildingInfo;
  int    Index;
  int    PreHight;
  int   *Record;
  int    UsedRecord;

  //
  // This question wants to get skyline. It inidcates if the height is changed, we need add the (Offset, Height) info.
  // We can save the height of every building in the queue. But we should have a way to determine a buillding from 0 to height and
  // height to 0. We use "-height" to inidcate the building is entered and use "height" to inidcate leaving the building.
  // We can sorted the inforamtion as ascending array and then we can easy to check the height is wehter changed from small to high.
  //
  // The conidition of height is changed:
  // For adding, we should add the member if it is first added item or the height isn't same with previous item.
  // For removing, we should add the member if it is last removed item or the height isn't same with previous item.
  //

  //
  // Initialzie Building info and sort it to ascending
  //
  BuildingInfo = malloc (buildingsSize * 2 * sizeof (DATA));
  for (Index = 0; Index < buildingsSize; Index++) {
    BuildingInfo[Index * 2].Index     = buildings[Index][0];
    BuildingInfo[Index * 2].Hight     = 0 - buildings[Index][2];
    BuildingInfo[Index * 2 + 1].Index = buildings[Index][1];
    BuildingInfo[Index * 2 + 1].Hight = buildings[Index][2];
  }
  qsort (BuildingInfo, buildingsSize * 2, sizeof (DATA), cmp);

  *returnSize  = 0;
  ReturnBuffer = (int **)malloc (buildingsSize * 2 * sizeof (int *));
  *returnColumnSizes = (int *) malloc (buildingsSize * 2 * sizeof (int));
  Record = (int *)malloc (buildingsSize * sizeof (int));

  //
  // Store the Build info in array with decending order than the first member is
  // the hightest value.
  //
  UsedRecord = 0;
  for (Index = 0; Index < buildingsSize * 2; Index++) {
    if (UsedRecord != 0) {
      PreHight = Record[0];
    }
    if (BuildingInfo[Index].Hight < 0) {
      UsedRecord = AddBuildInfo (Record, -BuildingInfo[Index].Hight, UsedRecord);
      if (UsedRecord != 1 && Record[0] == PreHight) {
        continue;
      }
    } else {
      UsedRecord = RemoveBuildInfo (Record, BuildingInfo[Index].Hight, UsedRecord);
      if (UsedRecord != 0 && Record[0] == PreHight) {
        continue;
      }
    }
    ReturnBuffer[*returnSize] = (int *)malloc (2 * sizeof (int));
    ReturnBuffer[*returnSize][0] = BuildingInfo[Index].Index;
    ReturnBuffer[*returnSize][1] = UsedRecord == 0 ? 0 : Record[0];
    (*returnColumnSizes)[*returnSize] = 2;
    (*returnSize)++;
  }
  free (BuildingInfo);
  free (Record);
  return ReturnBuffer;
}
#endif

#if 1
LIST_NODE   mPoolHead = {0, NULL};

LIST_NODE * CreateNewNode (void) {
  LIST_NODE *NewNode;

  if (mPoolHead.Next != NULL) {
    NewNode = mPoolHead.Next;
    mPoolHead.Next = mPoolHead.Next->Next;
    return NewNode;
  }
  return malloc (sizeof (LIST_NODE));
}


void RemoveNode (LIST_NODE *Node) {
  Node->Next = mPoolHead.Next;
  mPoolHead.Next = Node;
}


void AddBuildInfo (LIST_NODE *RecordHead, int Hight) {
  LIST_NODE     *Node;
  LIST_NODE     *PreNode;
  LIST_NODE     *NewNode;

  PreNode = RecordHead;
  Node    = RecordHead->Next;
  while (Node != NULL) {
    if (Hight > Node->Hight) {
       break;
    }
    PreNode = Node;
    Node = Node->Next;
  }
  NewNode = CreateNewNode ();
  NewNode->Hight = Hight;
  NewNode->Next = Node;
  PreNode->Next = NewNode;
}


void RemoveBuildInfo (LIST_NODE *RecordHead, int Hight) {
  LIST_NODE     *Node;
  LIST_NODE     *PreNode;

  PreNode = RecordHead;
  Node    = RecordHead->Next;
  while (Node != NULL) {
    if (Hight == Node->Hight) {
      PreNode->Next = Node->Next;
      RemoveNode (Node);
      break;
    }
    PreNode = Node;
    Node = Node->Next;
  }

}

//
// A city's skyline is the outer contour of the silhouette formed by all the buildings in that
// city when viewed from a distance. Given the locations and heights of all the buildings,
// return the skyline formed by these buildings collectively.
//
// The geometric information of each building is given in the array buildings where
// buildings[i] = [lefti, righti, heighti]:
//
// lefti is the x coordinate of the left edge of the ith building.
// righti is the x coordinate of the right edge of the ith building.
// heighti is the height of the ith building.
// You may assume all buildings are perfect rectangles grounded on an absolutely flat surface
// at height 0.
//
// The skyline should be represented as a list of "key points" sorted by their x-coordinate in the
// form [[x1,y1],[x2,y2],...]. Each key point is the left endpoint of some horizontal segment in
// the skyline except the last point in the list, which always has a y-coordinate 0 and is used to
// mark the skyline's termination where the rightmost building ends. Any ground between the leftmost
// and rightmost buildings should be part of the skyline's contour.
//
// Note: There must be no consecutive horizontal lines of equal height in the output skyline. For
// instance, [...,[2 3],[4 5],[7 5],[11 5],[12 7],...] is not acceptable; the three lines of height
// 5 should be merged into one in the final output as such: [...,[2 3],[4 5],[12 7],...]
//
// Input: buildings = [[2,9,10],[3,7,15],[5,12,12],[15,20,10],[19,24,8]]
// Output: [[2,10],[3,15],[7,12],[12,0],[15,10],[20,8],[24,0]]
//
// Input: buildings = [[0,2,3],[2,5,3]]
// Output: [[0,3],[5,0]]
//
// Runtime 201 ms
// Memory 10.23 MB
//
// Another mehtod is using merge sort. convert the building info to return info while split to one item.
// merge all of teh return info in merge than the final result is the answer.
//
// TODO: Can use this method to implement solution if I have time.
//
int** getSkyline(int** buildings, int buildingsSize, int* buildingsColSize, int* returnSize, int** returnColumnSizes){
  int         **ReturnBuffer;
  DATA        *BuildingInfo;
  int         Index;
  int         PreHight;
  LIST_NODE   RecordHead;

  //
  // Changing to use link list to implement record, but performance is worse. it is out of my expectation.
  //

  //
  // This question wants to get skyline. It inidcates if the height is changed, we need add the (Offset, Height) info.
  // We can save the height of every building in the queue. But we should have a way to determine a buillding from 0 to height and
  // height to 0. We use "-height" to inidcate the building is entered and use "height" to inidcate leaving the building.
  // We can sorted the inforamtion as ascending array and then we can easy to check the height is wehter changed from small to high.
  //
  // The conidition of height is changed:
  // For adding, we should add the member if it is first added item or the height isn't same with previous item.
  // For removing, we should add the member if it is last removed item or the height isn't same with previous item.
  //

  //
  // Initialzie Building info and sort it to ascending
  //
  BuildingInfo = malloc (buildingsSize * 2 * sizeof (DATA));
  for (Index = 0; Index < buildingsSize; Index++) {
    BuildingInfo[Index * 2].Index     = buildings[Index][0];
    BuildingInfo[Index * 2].Hight     = 0 - buildings[Index][2];
    BuildingInfo[Index * 2 + 1].Index = buildings[Index][1];
    BuildingInfo[Index * 2 + 1].Hight = buildings[Index][2];
  }
  qsort (BuildingInfo, buildingsSize * 2, sizeof (DATA), cmp);

  *returnSize  = 0;
  ReturnBuffer = (int **)malloc (buildingsSize * 2 * sizeof (int *));
  *returnColumnSizes = (int *) malloc (buildingsSize * 2 * sizeof (int));
  //
  // Store the Build info in array with decending order than the first member is
  // the hightest value.
  //
  RecordHead.Next = NULL;
  for (Index = 0; Index < buildingsSize * 2; Index++) {
    if (RecordHead.Next != NULL) {
      PreHight = RecordHead.Next->Hight;
    }
    if (BuildingInfo[Index].Hight < 0) {
      AddBuildInfo (&RecordHead, -BuildingInfo[Index].Hight);
      if (RecordHead.Next->Next != NULL && RecordHead.Next->Hight == PreHight) {
        continue;
      }
    } else {
      RemoveBuildInfo (&RecordHead, BuildingInfo[Index].Hight);
      if (RecordHead.Next != NULL  && RecordHead.Next->Hight == PreHight) {
        continue;
      }
    }
    ReturnBuffer[*returnSize] = (int *)malloc (2 * sizeof (int));
    ReturnBuffer[*returnSize][0] = BuildingInfo[Index].Index;
    ReturnBuffer[*returnSize][1] = RecordHead.Next == NULL ? 0 : RecordHead.Next->Hight;
    (*returnColumnSizes)[*returnSize] = 2;
    (*returnSize)++;
  }
  free (BuildingInfo);
  return ReturnBuffer;
}
#endif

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

int
main (
  void
  )
{
// Input: buildings = [[2,9,10],[3,7,15],[5,12,12],[15,20,10],[19,24,8]]
// Output: [[2,10],[3,15],[7,12],[12,0],[15,10],[20,8],[24,0]]
//
// Input: buildings = [[0,2,3],[2,5,3]]
// Output: [[0,3],[5,0]]
  int Matrix1Temp[5][3] = {{2,9,10}, {3,7,15}, {5,12,12}, {15,20,10}, {19,24,8}};
  int **Matrix1;
  int Matrix2Temp[2][3] = {{0,2,3},{2,5,3}};
  int **Matrix2;
  int Index;
  int ReturnSize;
  int *ReturnColSize;
  int **ReturnBuffer;

  Matrix1 = (int **)malloc (5 * sizeof (int *));
  for (Index = 0; Index < 5; Index++) {
    Matrix1[Index] = (int *)malloc (3 * sizeof (int));
    memcpy (Matrix1[Index], Matrix1Temp[Index], sizeof (int) * 3);
  }
  PrintTwoDimensionalArray (Matrix1, 5, 3);
  ReturnBuffer = getSkyline (Matrix1, 5, NULL, &ReturnSize, &ReturnColSize);
  PrintTwoDimensionalArray (ReturnBuffer, ReturnSize, 2);

  Matrix2 = (int **)malloc (2 * sizeof (int *));
  for (Index = 0; Index < 2; Index++) {
    Matrix2[Index] = (int *)malloc (3 * sizeof (int));
    memcpy (Matrix2[Index], Matrix2Temp[Index], sizeof (int) * 3);
  }
  PrintTwoDimensionalArray (Matrix2, 2, 3);
  ReturnBuffer = getSkyline (Matrix2, 2, NULL, &ReturnSize, &ReturnColSize);
  PrintTwoDimensionalArray (ReturnBuffer, ReturnSize, 2);
  return 0;
}