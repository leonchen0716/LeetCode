#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"

typedef struct {
  char            *Str;
  int             Count;
  UT_hash_handle hh;
} HASH_DATA;

HASH_DATA    *t;

HASH_DATA *FindValue (char *Str) {
    HASH_DATA     *Data;
    HASH_FIND_STR (t, Str, Data);
    return Data;
}


void AddValue (char *Str) {
     HASH_DATA *Data = (HASH_DATA *)malloc (sizeof(HASH_DATA));

     Data->Str   = Str;
     Data->Count = 1;
     HASH_ADD_STR(t, Str, Data);
}

void FreeHash (void) {
  HASH_DATA   *Data;
  HASH_DATA   *Temp;

  HASH_ITER(hh, t, Data, Temp) {
    HASH_DEL(t, Data);
    free(Data);
  }
}
// 
// 
// You have information about n different recipes. You are given a string array recipes and a 2D string array ingredients. 
// The ith recipe has the name recipes[i], and you can create it if you have all the needed ingredients from ingredients[i]. 
// A recipe can also be an ingredient for other recipes, i.e., ingredients[i] may contain a string that is in recipes.
// 
// You are also given a string array supplies containing all the ingredients that you initially have, and you have an infinite supply of all of them.
// 
// Return a list of all the recipes that you can create. You may return the answer in any order.
// 
// Note that two recipes may contain each other in their ingredients.
// 
// Runtime 95    ms   Beats  51.07%
// Memory  43.03 MB   Beats  42.55%
// 
//
char** findAllRecipes(char** recipes, int recipesSize, char*** ingredients, int ingredientsSize, int* ingredientsColSize, char** supplies, int suppliesSize, int* returnSize) {
  int   Index;
  int   *RecRecord;
  int   **IngredRecord;
  int   Row; 
  int   Col;
  bool  AllFound;
  bool  AnyFound;
  char  **SupportedRecipes;
  
  //
  // Add all of supplies string to hash table first.
  //
  t = NULL;
  for (Index = 0; Index < suppliesSize; Index++) {
    AddValue (supplies[Index]);
  }
  
  //
  // Implement cache to record the recipes and igredients result to speed up parsing.
  // 
  RecRecord    = calloc (recipesSize, sizeof (int));
  IngredRecord = calloc (ingredientsSize, sizeof (int *));
  for (Index = 0; Index < ingredientsSize; Index++) {
    IngredRecord[Index] = calloc (ingredientsColSize[Index], sizeof (int));
  }
  
  //
  // Skip loop until no any new ingredient is found in a loop.
  //
  AnyFound = true;
  while (AnyFound) {
    AnyFound = false;
    for (Row = 0; Row < ingredientsSize; Row++) {
      //
      // Needn't check again if the recipe already found. 
      //
      if (RecRecord[Row] == 1) {
        continue;
      }
      AllFound = true;
      for (Col = 0; Col < ingredientsColSize[Row]; Col++) {
        //
        // Needn't check again if the recipe already found. 
        //        
        if (IngredRecord[Row][Col] == 1) {
          continue;
        }
        if (FindValue (ingredients[Row][Col]) != NULL) {
          IngredRecord[Row][Col] = 1;
          AnyFound = true;  
        } else {
          AllFound = false;
        }
      }
      //
      // Add recipe to database if all of ingredienta are in database.
      // 
      if (AllFound) {
        AddValue (recipes[Row]);   
        RecRecord[Row] = 1;
      }
    }      
  }
  
  //
  // Return found recipes.
  //
  SupportedRecipes = calloc (recipesSize, sizeof (char *));   
  *returnSize = 0;
  for (Index = 0; Index < recipesSize; Index++) {
    if (RecRecord[Index] == 1) {
      SupportedRecipes[*returnSize] = recipes[Index];
      (*returnSize)++;
    } 
  }
  return SupportedRecipes;
}


int
main (
  void
  )
{
//  
//   In the case, I don't write test case by myself. Instead, I run my code in leetcode to make sure it works. 
//   Fortunately, the code get "Accepted" result.
// 
//   Example 1:
//   
//   Input: recipes = ["bread"], ingredients = [["yeast","flour"]], supplies = ["yeast","flour","corn"]
//   Output: ["bread"]
//   Explanation:
//   We can create "bread" since we have the ingredients "yeast" and "flour".
//   Example 2:
//   
//   Input: recipes = ["bread","sandwich"], ingredients = [["yeast","flour"],["bread","meat"]], supplies = ["yeast","flour","meat"]
//   Output: ["bread","sandwich"]
//   Explanation:
//   We can create "bread" since we have the ingredients "yeast" and "flour".
//   We can create "sandwich" since we have the ingredient "meat" and can create the ingredient "bread".
//   Example 3:
//   
//   Input: recipes = ["bread","sandwich","burger"], ingredients = [["yeast","flour"],["bread","meat"],["sandwich","meat","bread"]], supplies = ["yeast","flour","meat"]
//   Output: ["bread","sandwich","burger"]
//   Explanation:
//   We can create "bread" since we have the ingredients "yeast" and "flour".
//   We can create "sandwich" since we have the ingredient "meat" and can create the ingredient "bread".
//   We can create "burger" since we have the ingredient "meat" and can create the ingredients "bread" and "sandwich".
//
//  return 0;
}