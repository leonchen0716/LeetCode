//
// Binary search to find first item (if have multiple items with same value)
//
int FindFirstIndex(int *nums, int target, int numsSize){
  int Start;
  int Left;
  int Right;
  int Mid;

  Start = -1;
  Left = 0;
  Right = numsSize - 1;

  while(Left <= Right) {
    Mid = (Left + Right) / 2;
    if(nums[Mid] < target) {
      Left = Mid + 1;
    } else {
      Right = Mid - 1;
    }
    if(nums[Mid] == target) {
      Start = Mid;
    }
  }
  return Start;
}

//
// Binary search to find last item (if have multiple items with same value)
//
int FindLastIndex(int *nums, int target, int numsSize){
  int End;
  int Left;
  int Right;
  int Mid;

  End = -1;
  Left = 0;
  Right = numsSize - 1;

  while(Left <= Right){
    Mid = (Left + Right) / 2;
    if(nums[Mid] <= target) {
      Left = Mid + 1;
    } else {
      Right = Mid - 1;
    }
    if(nums[Mid] == target) {
      End = Mid;
    }
  }

  return End;
}