#include <stdio.h>
#include <stdLib.h>
#include <stdbool.h>

//
// Helper function to print record.
//
void printRecord (int *Record , int RecordLength) {
  int Index;

  printf ("The Record Length is %d\n", RecordLength);
  for (Index = 0; Index < RecordLength; Index++) {
    printf ("  %3d", Record[Index]);
  }
  printf ("\n");
}

void UpdateRecord (int *Record, int *RecordLength, int Lenght, int maxWidth) {
  int  SpaceCount;
  int  SpaceArea;
  int  Count;
  int  Index;
  int  NeedAddOne;

  //
  // Only one word in a line, need fill sapce
  //
  if (*RecordLength == 1) {
    Record[1] = maxWidth - Lenght;
    *RecordLength = 2;
    return;
  }

  SpaceArea = *RecordLength / 2;
  SpaceCount = maxWidth - (Lenght - SpaceArea);
  Count = SpaceCount / SpaceArea;
  NeedAddOne = SpaceCount % SpaceArea;
  for (Index = 1; Index < *RecordLength; Index += 2) {
    if (Index / 2 < NeedAddOne) {
      Record[Index] = Count + 1;
    } else {
      Record[Index] = Count;
    }
  }
}

void FillBuffer (char *Buffer, char **words, int From, int *Record, int RecordLength) {
  int Index;
  int Offset;

  Offset = 0;
  for (Index = 0; Index < RecordLength; Index++) {
    if (Index % 2 == 0) {
      memcpy (&Buffer[Offset], words[From++], Record[Index]);
    } else {
      memset (&Buffer[Offset], ' ',  Record[Index]);
    }
    Offset += Record[Index];
  }
}

void FillLastLineToBuffer (char *Buffer, char **words, int From, int *Record, int RecordLength, int RemainingSpace) {
  int Index;
  int Offset;

  Record[RecordLength]= RemainingSpace;
  FillBuffer (Buffer, words, From, Record, RecordLength + 1);

}

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
//
// Given an array of strings words and a width maxWidth, format the text such that each line has
// exactly maxWidth characters and is fully (left and right) justified.
//
// You should pack your words in a greedy approach; that is, pack as many words as you can in each line.
// Pad extra spaces ' ' when necessary so that each line has exactly maxWidth characters.
//
// Extra spaces between words should be distributed as evenly as possible. If the number of spaces on a
// line does not divide evenly between words, the empty slots on the left will be assigned more spaces
// than the slots on the right.
//
// For the last line of text, it should be left-justified and no extra space is inserted between words.
//
// Note:
//
// A word is defined as a character sequence consisting of non-space characters only.
// Each word's length is guaranteed to be greater than 0 and not exceed maxWidth.
// The input array words contains at least one word.
//
// Input: words = ["This", "is", "an", "example", "of", "text", "justification."], maxWidth = 16
// Output:
// [
//    "This    is    an",
//    "example  of text",
//    "justification.  "
// ]
//
//
char ** fullJustify(char ** words, int wordsSize, int maxWidth, int* returnSize){
  char **ReturnBuffer;
  int *Record;
  int  Index;
  int  IndexR;
  int  Length;
  int  FromIndex;
  int  NewStrLen;


  ReturnBuffer = (char **)calloc (wordsSize, sizeof (char *));
  Record = (int *)calloc (maxWidth + 2, sizeof (int));
  *returnSize = 0;
  Length = 0;
  IndexR = 0;
  for (Index = 0; Index <= wordsSize; Index++) {
    if (Index == wordsSize) {
      NewStrLen = 0;
    } else {
      NewStrLen = IndexR != 0 ? strlen (words[Index]) + 1 : strlen (words[Index]);
    }
    if (NewStrLen + Length >  maxWidth) {
      Index--;
      FromIndex = Index - IndexR / 2;
      UpdateRecord (Record, &IndexR, Length, maxWidth);
      ReturnBuffer[*returnSize] = (char *)calloc (maxWidth + 1, sizeof (char));
      FillBuffer (ReturnBuffer[*returnSize], words, FromIndex, Record, IndexR);
      (*returnSize)++;
      Length = 0;
      IndexR = 0;
      if (Index == wordsSize - 1) {
        Index--;
      }
    } else if (Index < wordsSize) {
      if (Length != 0) {
        Record[IndexR] = 1;
        Record[IndexR + 1] = strlen (words[Index]);
        Length += (Record[IndexR] + Record[IndexR + 1]);
        IndexR += 2;
      } else {
        Record[IndexR] = strlen (words[Index]);
        Length += Record[IndexR];
        IndexR++;
      }
    }
  }
  Index--;
  ReturnBuffer[*returnSize] = (char *)calloc (maxWidth + 1, sizeof (char));
  FillLastLineToBuffer (ReturnBuffer[*returnSize], words, Index - 1 - IndexR / 2, Record, IndexR, maxWidth - Length);
  (*returnSize)++;
  free (Record);
  return ReturnBuffer;
}

PrintStrings (char **ReturnBuffer, int ReturnSize) {

  int Row;

  printf ("The Words is %d \n", ReturnSize);
  for (Row = 0; Row < ReturnSize; Row++) {
    printf ("The string length is %d and string is \"%s\"\n", strlen (ReturnBuffer[Row]), ReturnBuffer[Row]);
  }
  printf ("\n");

}


void
main (
  void
  )
{
  char *words[7] = {"This", "is", "anxxxxxx", "example", "of", "text", "justification."};
  char *words2[6] = {"What","must","be","acknowledgment","shall","be"};
  char *words3[18] = {"Science","is","what","we","understand","well","enough","to","explain","to","a","computer.","Art","is","everything","else","we","do"};
  char *words4[1] = {"Sciencexxxxxxxxx"};
  int  ReturnSize;
  char **ReturnBuffer;

  ReturnBuffer = fullJustify (words, sizeof (words) / sizeof (char *), 16, &ReturnSize);
  printf ("The ReturnSize is %d\n", ReturnSize);
  PrintStrings (ReturnBuffer, ReturnSize);
  ReturnBuffer = fullJustify (words4, sizeof (words4) / sizeof (char *), 16, &ReturnSize);
  printf ("The ReturnSize is %d\n", ReturnSize);
  PrintStrings (ReturnBuffer, ReturnSize);
//  ReturnBuffer = fullJustify (words2, sizeof (words2) / sizeof (char *), 16, &ReturnSize);
//  printf ("The ReturnSize is %d\n", ReturnSize);
//  PrintStrings (ReturnBuffer, ReturnSize);
//  ReturnBuffer = fullJustify (words3, sizeof (words3) / sizeof (char *), 20, &ReturnSize);
//  printf ("The ReturnSize is %d\n", ReturnSize);
//  PrintStrings (ReturnBuffer, ReturnSize);
}