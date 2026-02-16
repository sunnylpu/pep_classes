/*
Problem: Largest Rectangle in Histogram
Link: https://leetcode.com/problems/largest-rectangle-in-histogram/
Difficulty: Hard

Description:
Given an array of integers heights representing the histogram's bar height where
the width of each bar is 1, return the area of the largest rectangle in the
histogram.

Example 1:
Input: heights = [2,1,5,6,2,3]
Output: 10
Explanation: The largest rectangle has height 5 and width 2, area = 5 * 2 = 10.

Example 2:
Input: heights = [2,4]
Output: 4

================================================================================
HOW TO START THINKING (Sochna Kaise Shuru Karein)
================================================================================

STEP 1: UNDERSTAND THE PROBLEM
-------------------------------
- Histogram diya gaya hai (bar chart)
- Har bar ki width = 1
- Heights array mein bar heights diye gaye hain
- Largest rectangle ka area nikalna hai jo histogram ke andar fit ho

Example samajhte hain:
heights = [2, 1, 5, 6, 2, 3]

Histogram:
    6
  5 6
  5 6   3
2 5 6 2 3
2 1 5 6 2 3

Largest rectangle: height=5, width=2 (indices 2,3)
Area = 5 * 2 = 10

STEP 2: THINK ABOUT SIMPLE APPROACH (Brute Force)
--------------------------------------------------
Approach 1: Check all possible rectangles
- For each bar as starting point
- For each bar as ending point
- Find minimum height in range
- Calculate area = min_height * width

Time: O(n³) - too slow!

Approach 2: For each bar, expand left and right
- For each bar i:
  - Expand left until height < heights[i]
  - Expand right until height < heights[i]
  - Area = heights[i] * width

Time: O(n²) - still slow for large inputs

STEP 3: OBSERVE THE PATTERN
----------------------------
Key Observations:
1. For each bar, we need to know:
   - How far left can we extend? (first bar shorter than current)
   - How far right can we extend? (first bar shorter than current)
2. This is "previous smaller" and "next smaller" problem
3. Monotonic Stack perfect for this!

Aha Moment! 💡
- Use stack to find previous smaller element (left boundary)
- Use stack to find next smaller element (right boundary)
- For each bar: area = height * (right - left - 1)

STEP 4: MONOTONIC STACK APPROACH (OPTIMAL)
-------------------------------------------
Algorithm:
1. Use stack to maintain increasing heights
2. When we find a smaller height:
   - Pop taller bars from stack
   - For each popped bar, calculate its max rectangle
   - Width = current_index - stack_top - 1
3. Process remaining bars in stack at end

Why this works?
- Stack maintains bars in increasing order
- When we pop a bar, we know:
  - Right boundary: current position (smaller bar)
  - Left boundary: previous element in stack (smaller bar)
  - Width: right - left - 1

Time: O(n), Space: O(n)

STEP 5: EDGE CASES
------------------
- Single bar: [5] → area = 5
- All increasing: [1,2,3,4] → largest = 4*1 = 4
- All decreasing: [4,3,2,1] → largest = 4*1 = 4
- All same: [3,3,3,3] → largest = 3*4 = 12

================================================================================
DRY RUN (Step-by-Step Execution)
================================================================================

Example: heights = [2, 1, 5, 6, 2, 3]

Initialize:
stack = []
maxArea = 0

i = 0: height = 2
-------------------
Stack empty, push index 0
stack = [0]

i = 1: height = 1
-------------------
heights[1]=1 < heights[stack.top()]=2
Pop index 0
Calculate area for bar at index 0:
  height = heights[0] = 2
  width = 1 - (-1) - 1 = 1 (no left boundary, current is 1)
  area = 2 * 1 = 2
  maxArea = max(0, 2) = 2

Push index 1
stack = [1]

i = 2: height = 5
-------------------
heights[2]=5 > heights[1]=1
Push index 2
stack = [1, 2]

i = 3: height = 6
-------------------
heights[3]=6 > heights[2]=5
Push index 3
stack = [1, 2, 3]

i = 4: height = 2
-------------------
heights[4]=2 < heights[3]=6
Pop index 3 (height=6):
  width = 4 - 2 - 1 = 1
  area = 6 * 1 = 6
  maxArea = max(2, 6) = 6

heights[4]=2 < heights[2]=5
Pop index 2 (height=5):
  width = 4 - 1 - 1 = 2
  area = 5 * 2 = 10
  maxArea = max(6, 10) = 10 ✓

heights[4]=2 > heights[1]=1
Push index 4
stack = [1, 4]

i = 5: height = 3
-------------------
heights[5]=3 > heights[4]=2
Push index 5
stack = [1, 4, 5]

End of array - process remaining:
----------------------------------
Pop index 5 (height=3):
  width = 6 - 4 - 1 = 1
  area = 3 * 1 = 3

Pop index 4 (height=2):
  width = 6 - 1 - 1 = 4
  area = 2 * 4 = 8

Pop index 1 (height=1):
  width = 6 - (-1) - 1 = 6
  area = 1 * 6 = 6

Final maxArea = 10 ✓

================================================================================
VISUAL REPRESENTATION
================================================================================

heights = [2, 1, 5, 6, 2, 3]

Histogram:
      6
    5 6
    5 6   3
  2 5 6 2 3
  2 1 5 6 2 3
  0 1 2 3 4 5 (indices)

Largest rectangle (height=5, width=2):
      6
    █ █
    █ █   3
  2 █ █ 2 3
  2 1 █ █ 2 3

Area = 5 * 2 = 10

Time Complexity: O(n)
Space Complexity: O(n)
*/

#include <iostream>
#include <stack>
#include <vector>
using namespace std;

class Solution {
public:
  int largestRectangleArea(vector<int> &heights) {
    stack<int> st; // Store indices
    int maxArea = 0;
    int n = heights.size();

    for (int i = 0; i < n; i++) {
      // Pop bars taller than current
      while (!st.empty() && heights[st.top()] > heights[i]) {
        int h = heights[st.top()];
        st.pop();

        // Calculate width
        int width = st.empty() ? i : i - st.top() - 1;
        maxArea = max(maxArea, h * width);
      }
      st.push(i);
    }

    // Process remaining bars
    while (!st.empty()) {
      int h = heights[st.top()];
      st.pop();
      int width = st.empty() ? n : n - st.top() - 1;
      maxArea = max(maxArea, h * width);
    }

    return maxArea;
  }
};

int main() {
  Solution sol;

  cout << "Test 1: heights = [2,1,5,6,2,3]" << endl;
  vector<int> h1 = {2, 1, 5, 6, 2, 3};
  cout << "Output: " << sol.largestRectangleArea(h1) << endl;
  cout << "Expected: 10" << endl << endl;

  cout << "Test 2: heights = [2,4]" << endl;
  vector<int> h2 = {2, 4};
  cout << "Output: " << sol.largestRectangleArea(h2) << endl;
  cout << "Expected: 4" << endl << endl;

  cout << "Test 3: heights = [3,3,3,3]" << endl;
  vector<int> h3 = {3, 3, 3, 3};
  cout << "Output: " << sol.largestRectangleArea(h3) << endl;
  cout << "Expected: 12 (3*4)" << endl;

  return 0;
}

/*
KEY INSIGHTS:
-------------
1. Monotonic stack for finding previous/next smaller elements
2. For each bar, calculate max rectangle with that bar as minimum height
3. Width determined by left and right boundaries (smaller bars)
4. O(n) solution using stack

SIMILAR PROBLEMS:
-----------------
- LeetCode 85: Maximal Rectangle
- LeetCode 42: Trapping Rain Water
- LeetCode 496: Next Greater Element I
*/
