/*
Problem: Product of Array Except Self
Link: https://leetcode.com/problems/product-of-array-except-self/
Difficulty: Medium

Description:
Given an integer array nums, return an array answer such that answer[i] is equal
to the product of all the elements of nums except nums[i].

Example:
Input: nums = [1,2,3,4]
Output: [24,12,8,6]

Time Complexity: O(n)
Space Complexity: O(1) excluding output array
*/

#include <iostream>
#include <vector>
using namespace std;

class Solution {
public:
  vector<int> productExceptSelf(vector<int> &nums) {
    int n = nums.size();
    vector<int> result(n, 1);

    // Left pass: result[i] contains product of all elements to the left
    int leftProduct = 1;
    for (int i = 0; i < n; i++) {
      result[i] = leftProduct;
      leftProduct *= nums[i];
    }

    // Right pass: multiply by product of all elements to the right
    int rightProduct = 1;
    for (int i = n - 1; i >= 0; i--) {
      result[i] *= rightProduct;
      rightProduct *= nums[i];
    }

    return result;
  }
};

int main() {
  Solution sol;

  vector<int> nums = {1, 2, 3, 4};
  vector<int> result = sol.productExceptSelf(nums);

  cout << "Input: ";
  for (int x : nums)
    cout << x << " ";
  cout << endl;

  cout << "Output: ";
  for (int x : result)
    cout << x << " ";
  cout << endl;

  return 0;
}
