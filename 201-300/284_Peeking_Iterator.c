#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>



int  mResult[3] = {1, 2, 3};
int  mIndex = -1;
int  mMaxIndex = 3;

struct Iterator {
	bool (*hasNext)();

	int (*next)();
};

bool MyHasNext () {
  if (mIndex + 1 == mMaxIndex) {
    return false;
  }
  return true;
}

int MyNext () {
 mIndex++;
 return mResult[mIndex];

}

struct Iterator MyTest = {MyHasNext, MyNext};




struct PeekingIterator {
  struct Iterator    *iterator;
  bool               hasPeeked;
  int                PeekedValue;
};

struct PeekingIterator* Constructor(struct Iterator* iter) {
    struct PeekingIterator* piter = malloc(sizeof(struct PeekingIterator));
    piter->iterator = iter;
    piter->hasPeeked = false;
    return piter;
}

int peek(struct PeekingIterator* obj) {

  if (obj->hasPeeked) {
    return obj->PeekedValue;
  }
  obj->hasPeeked = true;
  obj->PeekedValue = obj->iterator->next ();
  return obj->PeekedValue;
}

int next(struct PeekingIterator* obj) {

  if (obj->hasPeeked) {
    obj->hasPeeked = false;
    return obj->PeekedValue;
  }
  return obj->iterator->next ();
}

bool hasNext(struct PeekingIterator* obj) {
  return obj->hasPeeked || obj->iterator->hasNext ();
}

/**
 * Your PeekingIterator struct will be instantiated and called as such:
 * PeekingIterator* obj = peekingIteratorCreate(arr, arrSize);
 * int param_1 = peek(obj);
 * int param_2 = next(obj);
 * bool param_3 = hasNext(obj);
 * peekingIteratorFree(obj);
*/
//
// Design an iterator that supports the peek operation on a list in addition to the hasNext and the next operations.
//
// Implement the PeekingIterator class:
//
// PeekingIterator(int[] nums) Initializes the object with the given integer array nums.
// int next() Returns the next element in the array and moves the pointer to the next element.
// bool hasNext() Returns true if there are still elements in the array.
// int peek() Returns the next element in the array without moving the point
//
// Input
// ["PeekingIterator", "next", "peek", "next", "next", "hasNext"]
// [[[1, 2, 3]], [], [], [], [], []]
// Output
// [null, 1, 2, 2, 3, false]
//
// Explanation
// PeekingIterator peekingIterator = new PeekingIterator([1, 2, 3]); // [1,2,3]
// peekingIterator.next();    // return 1, the pointer moves to the next element [1,2,3].
// peekingIterator.peek();    // return 2, the pointer does not move [1,2,3].
// peekingIterator.next();    // return 2, the pointer moves to the next element [1,2,3]
// peekingIterator.next();    // return 3, the pointer moves to the next element [1,2,3]
// peekingIterator.hasNext(); // return False
//
// Runtime: 0 ms
// Memory Usage: 6.7 MB
//
int
main (
  void
  )
{
  struct PeekingIterator    *Obj;

  mIndex   = -1;
  mMaxIndex = 3;
  Obj = Constructor (&MyTest);
  printf ("Obj->next () %d\n", next (Obj));
  printf ("Obj->peek () %d\n", peek (Obj));
  printf ("Obj->peek () %d\n", peek (Obj));
  printf ("Obj->next () %d\n", next (Obj));
  printf ("Obj->hasnext () %d\n", hasNext (Obj));
  printf ("Obj->next () %d\n", next (Obj));
  printf ("Obj->hasnext () %d\n", hasNext (Obj));
}



