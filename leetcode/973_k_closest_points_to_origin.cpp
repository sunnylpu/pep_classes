/*
Problem: K Closest Points to Origin
Link: https://leetcode.com/problems/k-closest-points-to-origin/
Difficulty: Medium

Description:
Given an array of points where points[i] = [xi, yi] represents a point on the
X-Y plane and an integer k, return the k closest points to the origin (0, 0).

The distance between two points on the X-Y plane is the Euclidean distance
(i.e., √(x1 - x2)² + (y1 - y2)²).

You may return the answer in any order. The answer is guaranteed to be unique
(except for the order that it is in).

Example 1:
Input: points = [[1,3],[-2,2]], k = 1
Output: [[-2,2]]
Explanation:
The distance between (1, 3) and the origin is sqrt(10).
The distance between (-2, 2) and the origin is sqrt(8).
Since sqrt(8) < sqrt(10), (-2, 2) is closer to the origin.

Example 2:
Input: points = [[3,3],[5,-1],[-2,4]], k = 2
Output: [[3,3],[-2,4]]

================================================================================
HOW TO START THINKING (Sochna Kaise Shuru Karein)
================================================================================

STEP 1: UNDERSTAND THE PROBLEM
-------------------------------
- Hume points ka array mila hai: [[x1,y1], [x2,y2], ...]
- Har point ki origin (0,0) se distance calculate karni hai
- Distance formula: √(x² + y²)
- Goal: K sabse closest points return karne hain
- Order matter nahi karta (kisi bhi order mein return kar sakte hain)

STEP 2: THINK ABOUT SIMPLE APPROACH (Brute Force)
--------------------------------------------------
Sabse pehle dimag mein aata hai:

1. Har point ki distance calculate karo
2. Points ko distance ke basis pe sort karo
3. Pehle k points return karo

Pseudocode:
- Calculate distance for each point
- Sort all points by distance
- Return first k points

Problem with this:
- Time Complexity: O(n log n) - sorting all points
- Space Complexity: O(n) - storing distances
- Hume saare points sort karne ki zarurat nahi, sirf k closest chahiye

STEP 3: OBSERVE THE PATTERN
----------------------------
Key Observations:
1. Hume sirf k smallest distances chahiye (not all sorted)
2. "K smallest/largest" problems → Heap (Priority Queue) use kar sakte hain!
3. Distance compare karne ke liye √ ki zarurat nahi (x² + y² enough)
   - Kyunki: agar a² < b² toh √a² < √b² (monotonic function)

Aha Moment! 💡
- Max Heap use karo size k ka
- Agar heap size > k ho jaye, largest element remove karo
- End mein heap mein k smallest distances honge

STEP 4: HEAP APPROACH (OPTIMAL)
--------------------------------
Approach using Max Heap:

1. Max heap banao (largest distance on top)
2. Har point ke liye:
   - Distance calculate karo: dist = x² + y²
   - Heap mein add karo
   - Agar heap size > k: Top element (largest) remove karo
3. Heap mein remaining k points hi answer hain

Why Max Heap?
- Hume k SMALLEST chahiye
- Max heap top pe LARGEST rakhta hai
- Jab size > k, largest ko remove kar dete hain
- Baaki k smallest bach jaate hain

Alternative: Min Heap with all elements, then pop k times
- But max heap with size k is more efficient

STEP 5: EDGE CASES SOCHNA
--------------------------
- k = 1: Sirf ek closest point
- k = n: Saare points return karne hain
- Points at origin: [0,0] distance = 0
- Negative coordinates: [-2,2] → distance = 4 + 4 = 8
- k = 0: Empty result (though problem says k >= 1)

================================================================================
DRY RUN (Step-by-Step Execution)
================================================================================

Example: points = [[1,3], [-2,2], [5,8]], k = 2

Distance Calculation:
---------------------
Point [1,3]:   dist = 1² + 3² = 1 + 9 = 10
Point [-2,2]:  dist = (-2)² + 2² = 4 + 4 = 8
Point [5,8]:   dist = 5² + 8² = 25 + 64 = 89

Visual:
       |
    8  |     [5,8]
       |
    3  |  [1,3]
    2  | [-2,2]
       |
    ---+--------
      -2  1  5

Max Heap Process (size limit = k = 2):
---------------------------------------

Initial State:
Heap = []

Step 1: Process [1,3] (dist = 10)
----------------------------------
Add to heap: Heap = [(10, [1,3])]
Size = 1 ≤ k → Keep it

Heap state:
    10
   [1,3]

Step 2: Process [-2,2] (dist = 8)
----------------------------------
Add to heap: Heap = [(10, [1,3]), (8, [-2,2])]
Size = 2 ≤ k → Keep both

Heap state (max heap):
     10
   [1,3]
      \
       8
    [-2,2]

Step 3: Process [5,8] (dist = 89)
----------------------------------
Add to heap: Heap = [(89, [5,8]), (10, [1,3]), (8, [-2,2])]
Size = 3 > k → Remove largest (89)

After removal: Heap = [(10, [1,3]), (8, [-2,2])]

Final Heap state:
     10
   [1,3]
      \
       8
    [-2,2]

Final Result:
-------------
Extract all from heap: [[1,3], [-2,2]]
Answer: [[1,3], [-2,2]] ✓

Total comparisons: Much less than full sort!

================================================================================
ANOTHER DRY RUN: points = [[3,3], [5,-1], [-2,4]], k = 2
================================================================================

Distance Calculation:
Point [3,3]:   dist = 9 + 9 = 18
Point [5,-1]:  dist = 25 + 1 = 26
Point [-2,4]:  dist = 4 + 16 = 20

Sorted by distance: [3,3](18), [-2,4](20), [5,-1](26)

Max Heap Process (k = 2):
--------------------------

Step 1: Add [3,3] (dist=18)
Heap = [(18, [3,3])]
Size = 1 ≤ 2 ✓

Step 2: Add [5,-1] (dist=26)
Heap = [(26, [5,-1]), (18, [3,3])]
Size = 2 ≤ 2 ✓

Step 3: Add [-2,4] (dist=20)
Heap = [(26, [5,-1]), (18, [3,3]), (20, [-2,4])]
Size = 3 > 2 → Remove top (26, [5,-1])

Final Heap = [(20, [-2,4]), (18, [3,3])]

Answer: [[3,3], [-2,4]] ✓

================================================================================
WHY NOT SQRT?
================================================================================

Question: Distance = √(x² + y²), but we use x² + y²?

Answer: √ is monotonic increasing function
- If a < b, then √a < √b
- If x² + y² < a² + b², then √(x² + y²) < √(a² + b²)

Example:
Point A: [1,3] → dist² = 10 → dist = 3.16
Point B: [-2,2] → dist² = 8 → dist = 2.83

Comparison:
Using dist²: 8 < 10 → B is closer ✓
Using dist:  2.83 < 3.16 → B is closer ✓

Same result! But dist² avoids expensive sqrt() calculation.

Time Complexity: O(n log k)
- n points ko process karna
- Har point pe heap operation: O(log k)
- Total: O(n log k)

Space Complexity: O(k)
- Heap mein maximum k elements
*/

#include <cmath>
#include <iostream>
#include <queue>
#include <vector>
using namespace std;

class Solution {
public:
  vector<vector<int>> kClosest(vector<vector<int>> &points, int k) {
    // Max heap: stores {distance, point}
    // Larger distances will be on top
    auto cmp = [](pair<int, vector<int>> &a, pair<int, vector<int>> &b) {
      return a.first < b.first; // Max heap (larger distance on top)
    };

    priority_queue<pair<int, vector<int>>, vector<pair<int, vector<int>>>,
                   decltype(cmp)>
        maxHeap(cmp);

    for (auto &point : points) {
      int x = point[0];
      int y = point[1];
      int dist = x * x + y * y; // No need for sqrt

      maxHeap.push({dist, point});

      // If heap size exceeds k, remove the farthest point
      if (maxHeap.size() > k) {
        maxHeap.pop();
      }
    }

    // Extract k closest points from heap
    vector<vector<int>> result;
    while (!maxHeap.empty()) {
      result.push_back(maxHeap.top().second);
      maxHeap.pop();
    }

    return result;
  }
};

int main() {
  Solution sol;

  // Test case 1
  cout << "Test 1: points = [[1,3],[-2,2]], k = 1" << endl;
  vector<vector<int>> points1 = {{1, 3}, {-2, 2}};
  vector<vector<int>> result1 = sol.kClosest(points1, 1);
  cout << "Output: [";
  for (int i = 0; i < result1.size(); i++) {
    cout << "[" << result1[i][0] << "," << result1[i][1] << "]";
    if (i < result1.size() - 1)
      cout << ",";
  }
  cout << "]" << endl;
  cout << "Distance: sqrt("
       << (result1[0][0] * result1[0][0] + result1[0][1] * result1[0][1]) << ")"
       << endl;
  cout << endl;

  // Test case 2
  cout << "Test 2: points = [[3,3],[5,-1],[-2,4]], k = 2" << endl;
  vector<vector<int>> points2 = {{3, 3}, {5, -1}, {-2, 4}};
  vector<vector<int>> result2 = sol.kClosest(points2, 2);
  cout << "Output: [";
  for (int i = 0; i < result2.size(); i++) {
    cout << "[" << result2[i][0] << "," << result2[i][1] << "]";
    if (i < result2.size() - 1)
      cout << ",";
  }
  cout << "]" << endl;
  for (auto &p : result2) {
    int dist = p[0] * p[0] + p[1] * p[1];
    cout << "Point [" << p[0] << "," << p[1] << "] distance² = " << dist
         << endl;
  }
  cout << endl;

  // Test case 3
  cout << "Test 3: points = [[1,3],[-2,2],[5,8],[0,1]], k = 3" << endl;
  vector<vector<int>> points3 = {{1, 3}, {-2, 2}, {5, 8}, {0, 1}};
  vector<vector<int>> result3 = sol.kClosest(points3, 3);
  cout << "Output: [";
  for (int i = 0; i < result3.size(); i++) {
    cout << "[" << result3[i][0] << "," << result3[i][1] << "]";
    if (i < result3.size() - 1)
      cout << ",";
  }
  cout << "]" << endl;

  return 0;
}

/*
KEY INSIGHTS:
-------------
1. "K smallest/largest" → Think Heap/Priority Queue
2. Max heap of size k keeps k smallest elements
3. No need for sqrt() - x² + y² is sufficient for comparison
4. Time: O(n log k) better than O(n log n) sorting

COMMON MISTAKES TO AVOID:
-------------------------
1. Using min heap incorrectly (need max heap for k smallest)
2. Calculating sqrt() unnecessarily (expensive operation)
3. Sorting entire array when only k elements needed
4. Forgetting to handle negative coordinates (use x², y²)

SIMILAR PROBLEMS:
-----------------
- LeetCode 215: Kth Largest Element in an Array
- LeetCode 347: Top K Frequent Elements
- LeetCode 692: Top K Frequent Words
- LeetCode 703: Kth Largest Element in a Stream

ALTERNATIVE APPROACHES:
-----------------------
1. Sorting: O(n log n) time, O(1) space
2. QuickSelect: O(n) average, O(n²) worst case
3. Max Heap: O(n log k) time, O(k) space ✓ (Best for small k)
*/
