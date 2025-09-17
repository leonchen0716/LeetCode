#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"


//
// Design a food rating system that can do the following:
//
// Modify the rating of a food item listed in the system.
// Return the highest-rated food item for a type of cuisine in the system.
// Implement the FoodRatings class:
//
// FoodRatings(String[] foods, String[] cuisines, int[] ratings) Initializes the system.
// The food items are described by foods, cuisines and ratings, all of which have a length
// of n.
// foods[i] is the name of the ith food,
// cuisines[i] is the type of cuisine of the ith food, and
// ratings[i] is the initial rating of the ith food.
// void changeRating(String food, int newRating) Changes the rating of the food item with
// the name food.
// String highestRated(String cuisine) Returns the name of the food item that has the highest
// rating for the given type of cuisine. If there is a tie, return the item with the lexicographically
// smaller name.
// Note that a string x is lexicographically smaller than string y if x comes before y in dictionary order,
// that is, either x is a prefix of y, or if i is the first position such that x[i] != y[i], then x[i] comes before y[i] in alphabetic order.
//
//
// Constraints:
//
// 1 <= n <= 2 * 104
// n == foods.length == cuisines.length == ratings.length
// 1 <= foods[i].length, cuisines[i].length <= 10
// foods[i], cuisines[i] consist of lowercase English letters.
// 1 <= ratings[i] <= 108
// All the strings in foods are distinct.
// food will be the name of a food item in the system across all calls to changeRating.
// cuisine will be a type of cuisine of at least one food item in the system across all calls to highestRated.
// At most 2 * 104 calls in total will be made to changeRating and highestRated.
//
//

//
// I will not implement solution for this problem this time. For my policy, I don't implement solution for
// hard prolem or multiple functions problem.  This is is a multile functions problem and I also think this
// problem is a hard problem for C language (but not hard for C++, python or other high level language.)
// How to implement this function.
// 1. foodRatingsCreate (). Create strcutrue contains Food + cuisin + score and using Food as key to create hash map.
//    (1) store this HASH in the structure.
//    (2) We can use Max heap to store cuisine (Score from High to low, if score is euqal, use lexicographically smallest string
//       from food.). We will multiple cuisines to store all of food.
// 2. in foodRatingsHighestRated () we need provide highest rated food in specific cuisine.
//    Find cuisin hash and get the first item.
//
// 3. In foodRatingsChangeRating () we should get food by name and change the rating of this food.
//    (1). Find food name from hash.
//    (2). Using binary search to find Food + Score in specific cuisin heap.
//    (3). Remove this item from heap.
//    (4). Add new item to heap.
// 4. foodRatingsFree ()
//    free resource.
//
//
//


typedef struct {

} FoodRatings;


FoodRatings* foodRatingsCreate(char** foods, int foodsSize, char** cuisines, int cuisinesSize, int* ratings, int ratingsSize) {

}

void foodRatingsChangeRating(FoodRatings* obj, char* food, int newRating) {

}

char* foodRatingsHighestRated(FoodRatings* obj, char* cuisine) {

}

void foodRatingsFree(FoodRatings* obj) {

}

/**
 * Your FoodRatings struct will be instantiated and called as such:
 * FoodRatings* obj = foodRatingsCreate(foods, foodsSize, cuisines, cuisinesSize, ratings, ratingsSize);
 * foodRatingsChangeRating(obj, food, newRating);

 * char* param_2 = foodRatingsHighestRated(obj, cuisine);

 * foodRatingsFree(obj);
*/
int
main (
  void
  )
{
  int  Result;
  //
  //
  // Example 1:
  //
  // Input
  // ["FoodRatings", "highestRated", "highestRated", "changeRating", "highestRated", "changeRating", "highestRated"]
  // [[["kimchi", "miso", "sushi", "moussaka", "ramen", "bulgogi"], ["korean", "japanese", "japanese", "greek", "japanese", "korean"], [9, 12, 8, 15, 14, 7]], ["korean"], ["japanese"], ["sushi", 16], ["japanese"], ["ramen", 16], ["japanese"]]
  // Output
  // [null, "kimchi", "ramen", null, "sushi", null, "ramen"]
  //
  // Explanation
  // FoodRatings foodRatings = new FoodRatings(["kimchi", "miso", "sushi", "moussaka", "ramen", "bulgogi"], ["korean", "japanese", "japanese", "greek", "japanese", "korean"], [9, 12, 8, 15, 14, 7]);
  // foodRatings.highestRated("korean"); // return "kimchi"
  //                                     // "kimchi" is the highest rated korean food with a rating of 9.
  // foodRatings.highestRated("japanese"); // return "ramen"
  //                                       // "ramen" is the highest rated japanese food with a rating of 14.
  // foodRatings.changeRating("sushi", 16); // "sushi" now has a rating of 16.
  // foodRatings.highestRated("japanese"); // return "sushi"
  //                                       // "sushi" is the highest rated japanese food with a rating of 16.
  // foodRatings.changeRating("ramen", 16); // "ramen" now has a rating of 16.
  // foodRatings.highestRated("japanese"); // return "ramen"
  //                                       // Both "sushi" and "ramen" have a rating of 16.
  //                                       // However, "ramen" is lexicographically smaller than "sushi".
  //
  //
  printf ("\n\n");

  return 0;
}