/*
Problem: Count the Number of Inversions
Link: https://leetcode.com/problems/count-the-number-of-inversions/
Difficulty: Hard

Description:
You are given an integer n and a 2D array requirements, where requirements[i] =
[endi, cnti] represents the end index and the inversion count of each
requirement.

A pair of indices (i, j) is called an inversion if:
- i < j and nums[i] > nums[j]

Return the number of permutations perm of [0, 1, 2, ..., n - 1] such that for
all requirements[i], perm[0..endi] has exactly cnti inversions.

Since the answer may be very large, return it modulo 10^9 + 7.

Example 1:
Input: n = 3, requirements = [[2,2],[0,0]]
Output: 2
Explanation:
The two permutations are:
- [2, 0, 1]: prefix [2] has 0 inversions, prefix [2, 0, 1] has 2 inversions.
- [1, 2, 0]: prefix [1] has 0 inversions, prefix [1, 2, 0] has 2 inversions.

Example 2:
Input: n = 3, requirements = [[2,2],[1,1],[0,0]]
Output: 1
Explanation:
The only permutation is [2, 0, 1]:
- prefix [2] has 0 inversions.
- prefix [2, 0] has 1 inversion: (0, 1).
- prefix [2, 0, 1] has 2 inversions: (0, 1) and (0, 2).

================================================================================
HOW TO START THINKING (Sochna Kaise Shuru Karein)
================================================================================

STEP 1: UNDERSTAND THE PROBLEM
-------------------------------
- Hume n numbers ka permutation banana hai: [0, 1, 2, ..., n-1]
- Inversion kya hai? Pair (i,j) jahan i < j but nums[i] > nums[j]
- Requirements: Specific positions pe exact inversions chahiye
- Example: [2,0,1] mein inversions:
  - (0,1): 2 > 0 ✓
  - (0,2): 2 > 1 ✓
  - Total: 2 inversions

Key Understanding:
- Permutation build karte time inversions track karne hain
- Har requirement position pe exact count match hona chahiye
- Count kitne valid permutations hain

STEP 2: THINK ABOUT SIMPLE APPROACH (Brute Force)
--------------------------------------------------
Sabse pehle dimag mein aata hai:

Approach: Generate all permutations
1. Saare n! permutations generate karo
2. Har permutation ke liye inversions count karo
3. Check karo ki requirements satisfy hoti hain
4. Valid permutations count karo

Problem with this:
- Time Complexity: O(n! * n²) - factorial time!
- For n=10: 10! = 3,628,800 permutations
- For n=300: Impossible! (10^614 permutations)
- Clearly not feasible

STEP 3: OBSERVE THE PATTERN
----------------------------
Key Observations:
1. Hume permutation build karna hai step by step
2. Har step pe inversions count track kar sakte hain
3. "Count ways" + "constraints" → Dynamic Programming!
4. State: Position + Inversions count

Aha Moment! 💡
- DP state: dp[i][j] = ways to place first i numbers with j inversions
- Jab i-th number add karte hain, kitne inversions add hote hain?
- If we place number at position k, it creates k inversions
  (with all numbers to its right)

STEP 4: DYNAMIC PROGRAMMING APPROACH
-------------------------------------
DP Definition:
dp[i][j] = number of ways to arrange first i numbers (0 to i-1)
           such that there are exactly j inversions

Base Case:
dp[0][0] = 1 (empty array, 0 inversions)
dp[0][j] = 0 for j > 0

Transition:
When adding i-th number to permutation of (i-1) numbers:
- We can insert it at any position from 0 to i-1
- If inserted at position k from right, it creates k inversions
- dp[i][j] = sum of dp[i-1][j-k] for k = 0 to min(i-1, j)

Why this works?
- Inserting at rightmost: 0 inversions (smaller than all)
- Inserting at leftmost: (i-1) inversions (larger than all)
- Inserting at position k from right: k inversions

Requirements Integration:
- Check requirements at each position
- If requirement exists at position i, only consider that inversion count
- Otherwise, consider all possible counts

STEP 5: EDGE CASES SOCHNA
--------------------------
- n = 2: Simple case, only 2 permutations
- All requirements same: Only one valid count
- Impossible requirements: Return 0
- Maximum inversions: n*(n-1)/2 (decreasing order)
- Minimum inversions: 0 (increasing order)

================================================================================
DRY RUN (Step-by-Step Execution)
================================================================================

Example: n = 3, requirements = [[2,2], [0,0]]

Understanding Requirements:
---------------------------
requirements[0] = [2, 2]: At position 2 (full array), need 2 inversions
requirements[1] = [0, 0]: At position 0 (first element), need 0 inversions

Position 0 with 0 inversions means: First element must be smallest possible
that creates 0 inversions when alone.

Building DP Table:
------------------

dp[i][j] = ways to arrange first i numbers with j inversions

Initial:
dp[0][0] = 1

Step 1: Add first number (i=1)
-------------------------------
First number alone can have 0 inversions only
dp[1][0] = 1 (just place the number)
dp[1][j] = 0 for j > 0

Check requirement at position 0: need 0 inversions ✓
Only dp[1][0] = 1 is valid

Step 2: Add second number (i=2)
--------------------------------
Can insert second number at 2 positions:
- Position 0 (leftmost): creates 1 inversion
- Position 1 (rightmost): creates 0 inversions

From dp[1][0] = 1:
- Insert at pos 0: dp[2][1] += dp[1][0] = 1
- Insert at pos 1: dp[2][0] += dp[1][0] = 1

Result: dp[2][0] = 1, dp[2][1] = 1

Step 3: Add third number (i=3)
-------------------------------
Can insert third number at 3 positions:
- Position 0: creates 2 inversions
- Position 1: creates 1 inversion
- Position 2: creates 0 inversions

From dp[2][0] = 1:
- Insert at pos 0: dp[3][2] += dp[2][0] = 1
- Insert at pos 1: dp[3][1] += dp[2][0] = 1
- Insert at pos 2: dp[3][0] += dp[2][0] = 1

From dp[2][1] = 1:
- Insert at pos 0: dp[3][3] += dp[2][1] = 1
- Insert at pos 1: dp[3][2] += dp[2][1] = 1
- Insert at pos 2: dp[3][1] += dp[2][1] = 1

Result: dp[3][0]=1, dp[3][1]=2, dp[3][2]=2, dp[3][3]=1

Check requirement at position 2: need 2 inversions
Answer: dp[3][2] = 2 ✓

Visual Representation:
---------------------
Valid permutations with 2 inversions:
1. [2, 0, 1]: (2>0), (2>1) = 2 inversions ✓
2. [1, 2, 0]: (1>0), (2>0) = 2 inversions ✓

Both satisfy requirements!

================================================================================
ANOTHER DRY RUN: Understanding Inversion Creation
================================================================================

Example: Building [2, 0, 1]

Start: []
Add 0: [0] - 0 inversions

Add 1:
- Insert at left: [1, 0] - creates 1 inversion (1>0)
- Insert at right: [0, 1] - creates 0 inversions

Choose [0, 1] for now: 0 inversions total

Add 2:
- Insert at position 0: [2, 0, 1] - creates 2 inversions (2>0, 2>1)
- Insert at position 1: [0, 2, 1] - creates 1 inversion (2>1)
- Insert at position 2: [0, 1, 2] - creates 0 inversions

Choose position 0: [2, 0, 1] with 2 inversions ✓

Pattern:
--------
When inserting number at position k from right:
- All numbers to the right are smaller
- Creates k inversions

================================================================================
OPTIMIZATION: PREFIX SUM
================================================================================

Naive DP transition:
dp[i][j] = sum(dp[i-1][j-k]) for k = 0 to min(i-1, j)

This is O(n) per state, total O(n² * inversions)

Optimization using Prefix Sum:
prefix[i][j] = dp[i][0] + dp[i][1] + ... + dp[i][j]

Then:
dp[i][j] = prefix[i-1][j] - prefix[i-1][j-i] (if j >= i)
         = prefix[i-1][j] (if j < i)

This reduces transition to O(1)!

Time Complexity: O(n * max_inversions)
Space Complexity: O(n * max_inversions)

For this problem: O(n * 400) = O(120,000) operations
*/

#include <iostream>
#include <unordered_map>
#include <vector>
using namespace std;

class Solution {
public:
  int numberOfPermutations(int n, vector<vector<int>> &requirements) {
    const int MOD = 1e9 + 7;

    // Create a map for quick requirement lookup
    unordered_map<int, int> reqMap;
    int maxInv = 0;

    for (auto &req : requirements) {
      reqMap[req[0]] = req[1];
      maxInv = max(maxInv, req[1]);
    }

    // dp[i][j] = number of ways to arrange first i numbers with j inversions
    vector<vector<long long>> dp(n, vector<long long>(maxInv + 1, 0));

    // Base case: first number has 0 inversions
    if (reqMap.count(0) && reqMap[0] != 0) {
      return 0; // Impossible
    }
    dp[0][0] = 1;

    // Fill DP table
    for (int i = 1; i < n; i++) {
      // For each number of inversions
      for (int j = 0; j <= maxInv; j++) {
        // Try inserting i-th number at different positions
        // Position k from right creates k inversions
        for (int k = 0; k <= min(i, j); k++) {
          dp[i][j] = (dp[i][j] + dp[i - 1][j - k]) % MOD;
        }
      }

      // If there's a requirement at position i, keep only that count
      if (reqMap.count(i)) {
        int required = reqMap[i];
        for (int j = 0; j <= maxInv; j++) {
          if (j != required) {
            dp[i][j] = 0;
          }
        }
      }
    }

    // Answer is at position n-1 with required inversions
    return dp[n - 1][reqMap[n - 1]];
  }
};

int main() {
  Solution sol;

  // Test case 1
  cout << "Test 1: n = 3, requirements = [[2,2],[0,0]]" << endl;
  vector<vector<int>> req1 = {{2, 2}, {0, 0}};
  cout << "Output: " << sol.numberOfPermutations(3, req1) << endl;
  cout << "Expected: 2" << endl;
  cout << "Explanation: [2,0,1] and [1,2,0] both work" << endl << endl;

  // Test case 2
  cout << "Test 2: n = 3, requirements = [[2,2],[1,1],[0,0]]" << endl;
  vector<vector<int>> req2 = {{2, 2}, {1, 1}, {0, 0}};
  cout << "Output: " << sol.numberOfPermutations(3, req2) << endl;
  cout << "Expected: 1" << endl;
  cout << "Explanation: Only [2,0,1] satisfies all requirements" << endl
       << endl;

  // Test case 3
  cout << "Test 3: n = 2, requirements = [[0,0],[1,0]]" << endl;
  vector<vector<int>> req3 = {{0, 0}, {1, 0}};
  cout << "Output: " << sol.numberOfPermutations(2, req3) << endl;
  cout << "Expected: 1" << endl;
  cout << "Explanation: [0,1] has 0 inversions" << endl;

  return 0;
}

/*
KEY INSIGHTS:
-------------
1. Dynamic Programming for counting permutations
2. State: dp[i][j] = ways to place i numbers with j inversions
3. Inserting at position k from right creates k inversions
4. Requirements act as constraints on DP states
5. Prefix sum optimization reduces complexity

COMMON MISTAKES TO AVOID:
-------------------------
1. Not handling requirements correctly (must be exact count)
2. Forgetting modulo operation
3. Not checking impossible cases early
4. Incorrect inversion count calculation
5. Not optimizing with prefix sums (TLE for large inputs)

SIMILAR PROBLEMS:
-----------------
- LeetCode 315: Count of Smaller Numbers After Self
- LeetCode 493: Reverse Pairs
- LeetCode 1649: Create Sorted Array through Instructions
- LeetCode 2179: Count Good Triplets in an Array

COMPLEXITY ANALYSIS:
--------------------
Without optimization:
- Time: O(n² * maxInv) where maxInv ≤ 400
- Space: O(n * maxInv)

With prefix sum optimization:
- Time: O(n * maxInv)
- Space: O(n * maxInv)

For n=300, maxInv=400: ~120,000 operations (acceptable)
*/
