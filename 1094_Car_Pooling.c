#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

//
// There is a car with capacity empty seats. The vehicle only drives east (i.e., it cannot turn around and drive west).
//
// You are given the integer capacity and an array trips where trips[i] = [numPassengersi, fromi, toi] indicates that
// the ith trip has numPassengersi passengers and the locations to pick them up and drop them off are fromi and toi
// respectively. The locations are given as the number of kilometers due east from the car's initial location.
//
// Return true if it is possible to pick up and drop off all passengers for all the given trips, or false otherwise.
//
// Constraints:
//
// 1 <= trips.length <= 1000
// trips[i].length == 3
// 1 <= numPassengersi <= 100
// 0 <= fromi < toi <= 1000
// 1 <= capacity <= 105
//
// Runtime 0 ms        Beats  100.00%
// Memory  10.17 MB    Beats  64.71%
//
//
bool carPooling(int** trips, int tripsSize, int* tripsColSize, int capacity) {
  int Locations[1001] = {0};
  int Index;
  int Result;

  for (Index = 0; Index < tripsSize; Index++) {
    Locations[trips[Index][1]] += trips[Index][0];
    Locations[trips[Index][2]] -= trips[Index][0];
  }

  Result = 0;
  for (Index = 0; Index < 1001; Index++) {
    Result += Locations[Index];
    if (Result > capacity) {
      return false;
    }
  }

  return true;
}

int
main (
  void
  )
{
  bool Result;
  int  Cols;
  int  Index;
  int  Logs1[2][3] = {{2,1,5},{3,3,7}};
  int  **Logs;


  printf ("\n\n");

  Logs = malloc (2 * sizeof (int *));
  for (Index = 0; Index < 2; Index++) {
    Logs[Index] = malloc (3 * sizeof (int));
    memcpy (Logs[Index], Logs1[Index], sizeof (int) * 3);
  }
  Cols = 3;
  Result = carPooling ((int **)Logs, 2, &Cols, 4);
  if (!Result) {
    printf ("The car cannot take all of the passengers and the function returns it cannot so the result is passed.\n");
  } else {
    printf ("The car cannot take all of the passengers and the function returns it can so the result is failed.\n");
  }

  Cols = 3;
  Result = carPooling ((int **)Logs, 2, &Cols, 5);
  if (Result) {
    printf ("The car can take all of the passengers and the function returns it can so the result is passed.\n");
  } else {
    printf ("The car can take all of the passengers and the function returns it cannot so the result is failed.\n");
  }
}