#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

//
// TODO: Need study Indexed tree method from the C++ code below.
//

//public class NumArray {
//	/**
//	 * Binary Indexed Trees (BIT or Fenwick tree):
//	 * https://www.topcoder.com/community/data-science/data-science-
//	 * tutorials/binary-indexed-trees/
//	 *
//	 * Example: given an array a[0]...a[7], we use a array BIT[9] to
//	 * represent a tree, where index [2] is the parent of [1] and [3], [6]
//	 * is the parent of [5] and [7], [4] is the parent of [2] and [6], and
//	 * [8] is the parent of [4]. I.e.,
//	 *
//	 * BIT[] as a binary tree:
//	 *            ______________*
//	 *            ______*
//	 *            __*     __*
//	 *            *   *   *   *
//	 * indices: 0 1 2 3 4 5 6 7 8
//	 *
//	 * BIT[i] = ([i] is a left child) ? the partial sum from its left most
//	 * descendant to itself : the partial sum from its parent (exclusive) to
//	 * itself. (check the range of "__").
//	 *
//	 * Eg. BIT[1]=a[0], BIT[2]=a[1]+BIT[1]=a[1]+a[0], BIT[3]=a[2],
//	 * BIT[4]=a[3]+BIT[3]+BIT[2]=a[3]+a[2]+a[1]+a[0],
//	 * BIT[6]=a[5]+BIT[5]=a[5]+a[4],
//	 * BIT[8]=a[7]+BIT[7]+BIT[6]+BIT[4]=a[7]+a[6]+...+a[0], ...
//	 *
//	 * Thus, to update a[1]=BIT[2], we shall update BIT[2], BIT[4], BIT[8],
//	 * i.e., for current [i], the next update [j] is j=i+(i&-i) //double the
//	 * last 1-bit from [i].
//	 *
//	 * Similarly, to get the partial sum up to a[6]=BIT[7], we shall get the
//	 * sum of BIT[7], BIT[6], BIT[4], i.e., for current [i], the next
//	 * summand [j] is j=i-(i&-i) // delete the last 1-bit from [i].
//	 *
//	 * To obtain the original value of a[7] (corresponding to index [8] of
//	 * BIT), we have to subtract BIT[7], BIT[6], BIT[4] from BIT[8], i.e.,
//	 * starting from [idx-1], for current [i], the next subtrahend [j] is
//	 * j=i-(i&-i), up to j==idx-(idx&-idx) exclusive. (However, a quicker
//	 * way but using extra space is to store the original array.)
//	 */
//
//	int[] nums;
//	int[] BIT;
//	int n;
//
//	public NumArray(int[] nums) {
//		this.nums = nums;
//
//		n = nums.length;
//		BIT = new int[n + 1];
//		for (int i = 0; i < n; i++)
//			init(i, nums[i]);
//	}
//
//	public void init(int i, int val) {
//		i++;
//		while (i <= n) {
//			BIT[i] += val;
//			i += (i & -i);
//		}
//	}
//
//	void update(int i, int val) {
//		int diff = val - nums[i];
//		nums[i] = val;
//		init(i, diff);
//	}
//
//	public int getSum(int i) {
//		int sum = 0;
//		i++;
//		while (i > 0) {
//			sum += BIT[i];
//			i -= (i & -i);
//		}
//		return sum;
//	}
//
//	public int sumRange(int i, int j) {
//		return getSum(j) - getSum(i - 1);
//	}
//}

//
//Try to use binary indexed tree to implement this question.
//
// Runtime: 561 ms
// Memory Usage: 84.1 MB
//
typedef struct {
  int  Size;
  int  *Nums;
  int  *Org;
} NumArray;

int GetSum (NumArray *Array, int Index) {
  int Sum = 0;

  Index++;
  while (Index > 0) {
    Sum +=  Array->Nums[Index];
    Index -= (Index & -Index);
  }
  return Sum;
}


void InitItem (NumArray *Array, int Index, int Value) {
  Index++;
  while (Index <= Array->Size) {
    Array->Nums[Index] += Value;
    //
    // a Trick to extract the lowest set bit of Index;
    // Index & -Index == Index & (~Index + 1)
    //
    Index += (Index & -Index);
  }
}

NumArray* numArrayCreate(int* nums, int numsSize) {
  NumArray   *Array;
  int        Index;
  //
  // Build segment tree.
  //
  Array = (NumArray *)malloc (sizeof (NumArray));
  Array->Size = numsSize;
  Array->Nums = (int *)calloc ((numsSize + 1), sizeof (int));
  Array->Org = (int *)malloc (numsSize * sizeof (int));
  for (Index = 0; Index < numsSize; Index++) {
    InitItem (Array, Index, nums[Index]);
    Array->Org[Index] = nums[Index];
  }
  return Array;
}

void numArrayUpdate(NumArray* obj, int index, int val) {
  int Diff;

  Diff = val - obj->Org[index];
  obj->Org[index] = val;
  InitItem (obj, index, Diff);
}

int numArraySumRange(NumArray* obj, int left, int right) {
  return GetSum (obj, right) - GetSum (obj, left - 1);
}

void numArrayFree(NumArray* obj) {
  free (obj->Nums);
  free (obj->Org);
  free (obj);
}



#if 0

typedef struct {
  int  Size;
  int  *Nums;
} NumArray;


NumArray* numArrayCreate(int* nums, int numsSize) {
  NumArray   *Array;
  int        Index;
  //
  // Build segment tree.
  //
  Array = (NumArray *)malloc (sizeof (NumArray));
  Array->Size = numsSize;
  Array->Nums = (int *)malloc (numsSize * 2 * sizeof (int));
  for (Index = numsSize; Index < numsSize * 2; Index++) {
    Array->Nums[Index] = nums[Index - numsSize];
  }
  for (Index = numsSize  - 1; Index > 0; Index--) {
    Array->Nums[Index] = Array->Nums[Index * 2] + Array->Nums[Index * 2 + 1];
  }
  return Array;
}

void numArrayUpdate(NumArray* obj, int index, int val) {
  int  Left;
  int  Right;

  index += obj->Size;
  obj->Nums[index] = val;

  while (index > 0) {
    Left = index;
    Right = index;
    if (index % 2 == 0) {
      Right++;
    } else {
      Left--;
    }
    index /= 2;
    obj->Nums[index] = obj->Nums[Right] + obj->Nums[Left];
  }


}

int numArraySumRange(NumArray* obj, int left, int right) {
  int   Sum;

  left  += obj->Size;
  right += obj->Size;

  Sum = 0;
  while (left <= right) {
    if (left % 2 == 1) {
      Sum += obj->Nums[left];
      left++;
    }
    if (right % 2 == 0) {
      Sum += obj->Nums[right];
      right--;
    }
    right /= 2;
    left  /= 2;
  }
  return Sum;
}

void numArrayFree(NumArray* obj) {
  free (obj->Nums);
  free (obj);
}

#endif

#if 0

#define N 1000
int arr[N], segTree[4 * N];  // segTree 大小約為 4n

// 建構 Segment Tree
void build(int node, int start, int end) {
    if (start == end) {
        segTree[node] = arr[start];
    } else {
        int mid = (start + end) / 2;
        build(2*node, start, mid);
        build(2*node+1, mid+1, end);
        segTree[node] = segTree[2*node] + segTree[2*node+1];
    }
}

// 查詢區間總和
int query(int node, int start, int end, int l, int r) {
    if (r < start || end < l) return 0;  // 完全不重疊
    if (l <= start && end <= r) return segTree[node];  // 完全包含
    int mid = (start + end) / 2;
    int leftSum = query(2*node, start, mid, l, r);
    int rightSum = query(2*node+1, mid+1, end, l, r);
    return leftSum + rightSum;
}

// 更新某個元素
void update(int node, int start, int end, int idx, int val) {
    if (start == end) {
        arr[idx] = val;
        segTree[node] = val;
    } else {
        int mid = (start + end) / 2;
        if (idx <= mid)
            update(2*node, start, mid, idx, val);
        else
            update(2*node+1, mid+1, end, idx, val);
        segTree[node] = segTree[2*node] + segTree[2*node+1];
    }
}

  //
  //   example for query
  //
  //   start = 2, end = 4, l = 0, r = 7
  //   {0, 1, 2, 3, 4, 5, 6, 7}
  //
  //
  //                             28
  //              -------------     -------------
  //              6                            22
  //       -----     -----              -----     -----
  //       1             5              9             13
  //     |   |         |    |        |    |        |    |
  //    0      1      2      3      4      5      6      7
  //
  // 1.  (1) 0, 3, 2, 4  - 0, 1, 2, 4 - return 0
  //                     - 2, 3, 2, 4 - return value 5
  //
  //     (2) 4, 7, 2, 4  - 4, 5, 2, 4 - 4, 4, 2, 4  return value 4
  //                                  - 5, 5, 2, 4  return 0
  //                       5, 6, 2, 4 - return 0
  //
  // 5 + 4 = 9
  //
#endif
//
// Given an integer array nums, handle multiple queries of the following types:
//
// Update the value of an element in nums.
// Calculate the sum of the elements of nums between indices left and right inclusive where left <= right.
// Implement the NumArray class:
//
// NumArray(int[] nums) Initializes the object with the integer array nums.
// void update(int index, int val) Updates the value of nums[index] to be val.
// int sumRange(int left, int right) Returns the sum of the elements of nums between indices left and right inclusive (
// i.e. nums[left] + nums[left + 1] + ... + nums[right]).
//
// Input
// ["NumArray", "sumRange", "update", "sumRange"]
// [[[1, 3, 5]], [0, 2], [1, 2], [0, 2]]
// Output
// [null, 9, null, 8]
//
// Explanation
// NumArray numArray = new NumArray([1, 3, 5]);
// numArray.sumRange(0, 2); // return 1 + 3 + 5 = 9
// numArray.update(1, 2);   // nums = [1, 2, 5]
// numArray.sumRange(0, 2); // return 1 + 2 + 5 = 8
//
// refer to the solution from
// 1.https://leetcode.com/problems/range-sum-query-mutable/solution/
// 2.https://leetcode.com/articles/a-recursive-approach-to-segment-trees-range-sum-queries-lazy-propagation/
// 3.https://leetcode.com/problems/range-sum-query-mutable/discuss/75753/Java-using-Binary-Indexed-Tree-with-clear-explanation
//
// Runtime: 388 ms
// Memory Usage: 84 MB
//

int
main (
  void
  )
{
  int          Nums[3] = {1, 3, 5};
  NumArray     *Array;

  Array = numArrayCreate (Nums, 3);
  printf ("the range value is %d\n", numArraySumRange (Array, 0, 2));
  numArrayUpdate (Array, 1, 2);
  printf ("the range value is %d\n", numArraySumRange (Array, 0, 2));

}



