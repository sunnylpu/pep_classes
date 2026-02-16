/*
Problem: Container With Most Water
Link: https://leetcode.com/problems/container-with-most-water/
Difficulty: Medium

Description:
You are given an integer array height of length n. There are n vertical lines
drawn such that the two endpoints of the ith line are (i, 0) and (i, height[i]).
Find two lines that together with the x-axis form a container that contains the
most water.

Example:
Input: height = [1,8,6,2,5,4,8,3,7]
Output: 49
Explanation: The max area is between index 1 and 8: min(8,7) * (8-1) = 49

Time Complexity: O(n)
Space Complexity: O(1)
*/

#include <iostream>
#include <vector>
using namespace std;

class Solution {
public:
  int maxArea(vector<int> &height) {
    int left = 0;
    int right = height.size() - 1;
    int maxWater = 0;

    while (left < right) {
      int width = right - left;
      int h = min(height[left], height[right]);
      int area = width * h;

      maxWater = max(maxWater, area);

      if (height[left] < height[right]) {
        left++;
      } else {
        right--;
      }
    }

    return maxWater;
  }
};

int main() {
  Solution sol;

  vector<int> height = {1, 8, 6, 2, 5, 4, 8, 3, 7};

  cout << "Heights: ";
  for (int h : height)
    cout << h << " ";
  cout << endl;

  cout << "Max Area: " << sol.maxArea(height) << endl;

  return 0;
}
