/*
Problem: Longest Valid Parentheses
Link: https://leetcode.com/problems/longest-valid-parentheses/
Difficulty: Hard

Description:
Given a string containing just the characters '(' and ')', return the length of
the longest valid (well-formed) parentheses substring.

Example 1:
Input: s = "(()"
Output: 2
Explanation: The longest valid parentheses substring is "()".

Example 2:
Input: s = ")()())"
Output: 4
Explanation: The longest valid parentheses substring is "()()".

Example 3:
Input: s = ""
Output: 0

================================================================================
HOW TO START THINKING (Sochna Kaise Shuru Karein)
================================================================================

STEP 1: UNDERSTAND THE PROBLEM
-------------------------------
- String diya gaya hai sirf '(' aur ')' ka
- Longest VALID parentheses substring nikalna hai
- Valid means properly matched
- Return length (not the substring itself)

Example:
")()())" → valid parts: "()()" → length = 4

STEP 2: THINK ABOUT APPROACHES
-------------------------------
Approach 1: Brute Force
- Check all substrings
- For each, check if valid
- Time: O(n³) - too slow!

Approach 2: Dynamic Programming
- dp[i] = length of longest valid ending at i
- Time: O(n), Space: O(n)

Approach 3: Stack
- Use stack to track indices
- Time: O(n), Space: O(n)

Approach 4: Two Pass (Left-Right)
- Scan left to right, then right to left
- Time: O(n), Space: O(1) ✓ Best!

STEP 3: STACK APPROACH (INTUITIVE)
-----------------------------------
Algorithm:
1. Push -1 to stack (base for length calculation)
2. For each character:
   - If '(': push index
   - If ')':
     - Pop from stack
     - If stack empty: push current index (new base)
     - Else: length = current - stack.top()
3. Track maximum length

Why this works?
- Stack stores indices of unmatched '('
- When we match, calculate length from last unmatched position

STEP 4: TWO PASS APPROACH (OPTIMAL SPACE)
------------------------------------------
Left to Right:
- Count '(' as +1, ')' as -1
- When balanced (count=0), calculate length
- When count < 0, reset

Right to Left:
- Same but reversed
- Handles cases like "(()"

Time: O(n), Space: O(1)

================================================================================
DRY RUN - Stack Approach
================================================================================

Example: s = ")()())"

Initialize:
stack = [-1]
maxLen = 0

i = 0: char = ')'
-------------------
Pop from stack: -1
Stack empty, push current index
stack = [0]

i = 1: char = '('
-------------------
Push index 1
stack = [0, 1]

i = 2: char = ')'
-------------------
Pop from stack: 1 (matched with '(' at index 1)
Stack not empty
length = 2 - 0 = 2
maxLen = max(0, 2) = 2
stack = [0]

i = 3: char = '('
-------------------
Push index 3
stack = [0, 3]

i = 4: char = ')'
-------------------
Pop from stack: 3
Stack not empty
length = 4 - 0 = 4
maxLen = max(2, 4) = 4 ✓
stack = [0]

i = 5: char = ')'
-------------------
Pop from stack: 0
Stack empty, push current index
stack = [5]

Final maxLen = 4 ✓

Valid substring: "()()" at indices 1-4

================================================================================
VISUAL REPRESENTATION
================================================================================

s = ")()())"
     0 1 2 3 4 5

Invalid: )
Valid:     ( ) ( )
Invalid:           )

Longest valid: "()()" → length 4

Time Complexity: O(n)
Space Complexity: O(n) for stack, O(1) for two-pass
*/

#include <iostream>
#include <stack>
#include <string>
using namespace std;

class Solution {
public:
  // Approach 1: Stack
  int longestValidParentheses(string s) {
    stack<int> st;
    st.push(-1); // Base for length calculation
    int maxLen = 0;

    for (int i = 0; i < s.length(); i++) {
      if (s[i] == '(') {
        st.push(i);
      } else {
        st.pop();
        if (st.empty()) {
          st.push(i); // New base
        } else {
          maxLen = max(maxLen, i - st.top());
        }
      }
    }

    return maxLen;
  }

  // Approach 2: Two Pass (O(1) space)
  int longestValidParenthesesTwoPass(string s) {
    int left = 0, right = 0, maxLen = 0;

    // Left to right
    for (char c : s) {
      if (c == '(')
        left++;
      else
        right++;

      if (left == right) {
        maxLen = max(maxLen, 2 * right);
      } else if (right > left) {
        left = right = 0;
      }
    }

    left = right = 0;

    // Right to left
    for (int i = s.length() - 1; i >= 0; i--) {
      if (s[i] == '(')
        left++;
      else
        right++;

      if (left == right) {
        maxLen = max(maxLen, 2 * left);
      } else if (left > right) {
        left = right = 0;
      }
    }

    return maxLen;
  }
};

int main() {
  Solution sol;

  cout << "Test 1: s = \"(()\"" << endl;
  cout << "Output: " << sol.longestValidParentheses("(()") << endl;
  cout << "Expected: 2" << endl << endl;

  cout << "Test 2: s = \")()())\"" << endl;
  cout << "Output: " << sol.longestValidParentheses(")()())") << endl;
  cout << "Expected: 4" << endl << endl;

  cout << "Test 3: s = \"\"" << endl;
  cout << "Output: " << sol.longestValidParentheses("") << endl;
  cout << "Expected: 0" << endl << endl;

  cout << "Test 4 (Two Pass): s = \")()())\"" << endl;
  cout << "Output: " << sol.longestValidParenthesesTwoPass(")()())") << endl;
  cout << "Expected: 4" << endl;

  return 0;
}

/*
KEY INSIGHTS:
-------------
1. Stack approach: Track indices of unmatched parentheses
2. Two-pass approach: O(1) space optimization
3. Handle edge cases: all '(', all ')', empty string

SIMILAR PROBLEMS:
-----------------
- LeetCode 20: Valid Parentheses
- LeetCode 22: Generate Parentheses
- LeetCode 301: Remove Invalid Parentheses
*/
