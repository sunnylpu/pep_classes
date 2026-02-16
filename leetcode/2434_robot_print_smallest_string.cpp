/*
Problem: Using a Robot to Print the Lexicographically Smallest String
Link:
https://leetcode.com/problems/using-a-robot-to-print-the-lexicographically-smallest-string/
Difficulty: Medium

Description:
You are given a string s and a robot that currently holds an empty string t.
Apply one of the following operations until s and t are both empty:

1. Remove the first character of s and append it to t.
2. Remove the last character of t and append it to the paper (result).

Return the lexicographically smallest string that can be written on the paper.

Example 1:
Input: s = "zza"
Output: "azz"
Explanation:
- Take 'z' from s, t = "z"
- Take 'z' from s, t = "zz"
- Take 'a' from s, t = "zza"
- Write 'a' from t, paper = "a", t = "zz"
- Write 'z' from t, paper = "az", t = "z"
- Write 'z' from t, paper = "azz", t = ""

Example 2:
Input: s = "bac"
Output: "abc"

Example 3:
Input: s = "bdda"
Output: "addb"

================================================================================
HOW TO START THINKING (Sochna Kaise Shuru Karein)
================================================================================

STEP 1: UNDERSTAND THE PROBLEM
-------------------------------
- String s diya gaya hai (input queue)
- Empty string t hai (stack - LIFO)
- Do operations allowed:
  1. s ka first character → t mein append (push to stack)
  2. t ka last character → paper pe write (pop from stack)
- Goal: Lexicographically smallest string banana hai

Key insight: s acts as QUEUE, t acts as STACK

Example:
s = "zza"
We want output = "azz" (smallest possible)

STEP 2: THINK ABOUT SIMPLE APPROACH (Brute Force)
--------------------------------------------------
Approach: Try all possible sequences
- At each step, decide: push from s or pop from t?
- Try all combinations
- Return smallest result

Problem:
- Exponential possibilities: 2^n decisions
- Time: O(2^n) - too slow!

STEP 3: OBSERVE THE PATTERN
----------------------------
Key Observations:
1. Hume smallest characters pehle chahiye
2. Agar t mein chota character hai aur s mein bade hain, toh t se pop karo
3. Agar s mein aage chota character aa sakta hai, toh wait karo

Greedy Strategy:
- Pop from t jab:
  - t.top() <= smallest character remaining in s
- Otherwise, push from s to t

Aha Moment! 💡
- Track minimum character in remaining part of s
- Use frequency array to know what characters are left
- Greedily pop from t when it's optimal

STEP 4: GREEDY + STACK APPROACH (OPTIMAL)
------------------------------------------
Algorithm:
1. Count frequency of each character in s
2. Track minimum character in remaining s
3. For each character in s:
   - Decrease its frequency
   - Push to stack t
   - While t is not empty AND t.top() <= min remaining char:
     - Pop from t and add to result
     - Update min remaining char
4. Pop all remaining from t

Why this works?
- We only pop from t when it's safe (no smaller char coming)
- Greedy choice: always write smallest possible character

STEP 5: EDGE CASES
------------------
- Single character: "a" → "a"
- All same: "aaa" → "aaa"
- Already sorted: "abc" → "abc"
- Reverse sorted: "cba" → "abc"
- Duplicates: "zza" → "azz"

================================================================================
DRY RUN (Step-by-Step Execution)
================================================================================

Example: s = "zza"

Step 1: Count frequencies
--------------------------
freq = {z: 2, a: 1}
minChar = 'a' (smallest in s)

Step 2: Process each character
-------------------------------

i = 0: char = 'z'
-------------------
freq['z']-- → freq = {z: 1, a: 1}
Push 'z' to t
t = ['z']

Check: t.top() = 'z', minChar = 'a'
'z' > 'a', so don't pop (smaller char coming)

result = ""

i = 1: char = 'z'
-------------------
freq['z']-- → freq = {z: 0, a: 1}
Push 'z' to t
t = ['z', 'z']

Check: t.top() = 'z', minChar = 'a'
'z' > 'a', so don't pop

result = ""

i = 2: char = 'a'
-------------------
freq['a']-- → freq = {z: 0, a: 0}
Push 'a' to t
t = ['z', 'z', 'a']

Update minChar: All frequencies are 0, so minChar = 'z' (or infinity)

Check: t.top() = 'a', minChar = 'z'
'a' <= 'z', so POP!
result = "a"
t = ['z', 'z']

Check: t.top() = 'z', minChar = 'z'
'z' <= 'z', so POP!
result = "az"
t = ['z']

Check: t.top() = 'z', minChar = 'z'
'z' <= 'z', so POP!
result = "azz"
t = []

Final result: "azz" ✓

================================================================================
ANOTHER DRY RUN: s = "bac"
================================================================================

freq = {b: 1, a: 1, c: 1}
minChar = 'a'

i = 0: char = 'b'
-------------------
freq['b']-- → {b: 0, a: 1, c: 1}
Push 'b' to t
t = ['b']

Check: 'b' > 'a', don't pop
result = ""

i = 1: char = 'a'
-------------------
freq['a']-- → {b: 0, a: 0, c: 1}
Push 'a' to t
t = ['b', 'a']

minChar = 'c' (only c left)

Check: 'a' < 'c', POP!
result = "a"
t = ['b']

Check: 'b' < 'c', POP!
result = "ab"
t = []

i = 2: char = 'c'
-------------------
freq['c']-- → {b: 0, a: 0, c: 0}
Push 'c' to t
t = ['c']

minChar = infinity (all done)

Check: 'c' <= infinity, POP!
result = "abc"
t = []

Final result: "abc" ✓

================================================================================
VISUAL REPRESENTATION
================================================================================

s = "zza"

Step-by-step:

s: [z, z, a]     t: []          paper: ""
   ↓
s: [z, a]        t: [z]         paper: ""
   ↓
s: [a]           t: [z, z]      paper: ""
   ↓
s: []            t: [z, z, a]   paper: ""
                     ↓ pop
s: []            t: [z, z]      paper: "a"
                     ↓ pop
s: []            t: [z]         paper: "az"
                     ↓ pop
s: []            t: []          paper: "azz" ✓

Pattern:
- Push all to stack first
- Then pop in order when safe

Time Complexity: O(n)
- Single pass through s
- Each character pushed/popped once

Space Complexity: O(n)
- Stack t can have at most n characters
- Frequency array: O(26) = O(1)
*/

#include <iostream>
#include <stack>
#include <string>
#include <vector>
using namespace std;

class Solution {
public:
  string robotWithString(string s) {
    // Frequency count of remaining characters
    vector<int> freq(26, 0);
    for (char c : s) {
      freq[c - 'a']++;
    }

    stack<char> t;
    string result = "";

    for (char c : s) {
      // Decrease frequency of current character
      freq[c - 'a']--;

      // Push current character to stack
      t.push(c);

      // Find minimum character in remaining string
      char minChar = 'z' + 1; // Start with value larger than 'z'
      for (int i = 0; i < 26; i++) {
        if (freq[i] > 0) {
          minChar = 'a' + i;
          break;
        }
      }

      // Pop from stack while top is <= minimum remaining
      while (!t.empty() && t.top() <= minChar) {
        result += t.top();
        t.pop();
      }
    }

    // Pop any remaining characters from stack
    while (!t.empty()) {
      result += t.top();
      t.pop();
    }

    return result;
  }
};

int main() {
  Solution sol;

  // Test case 1
  cout << "Test 1: s = \"zza\"" << endl;
  cout << "Output: \"" << sol.robotWithString("zza") << "\"" << endl;
  cout << "Expected: \"azz\"" << endl << endl;

  // Test case 2
  cout << "Test 2: s = \"bac\"" << endl;
  cout << "Output: \"" << sol.robotWithString("bac") << "\"" << endl;
  cout << "Expected: \"abc\"" << endl << endl;

  // Test case 3
  cout << "Test 3: s = \"bdda\"" << endl;
  cout << "Output: \"" << sol.robotWithString("bdda") << "\"" << endl;
  cout << "Expected: \"addb\"" << endl << endl;

  // Test case 4 - Already sorted
  cout << "Test 4: s = \"abc\"" << endl;
  cout << "Output: \"" << sol.robotWithString("abc") << "\"" << endl;
  cout << "Expected: \"abc\"" << endl << endl;

  // Test case 5 - Reverse sorted
  cout << "Test 5: s = \"cba\"" << endl;
  cout << "Output: \"" << sol.robotWithString("cba") << "\"" << endl;
  cout << "Expected: \"abc\"" << endl;

  return 0;
}

/*
KEY INSIGHTS:
-------------
1. Greedy approach: pop from stack when it's optimal
2. Track minimum character in remaining string
3. Use frequency array to know what's left
4. Stack (t) acts as temporary storage
5. Pop when stack top <= min remaining character

COMMON MISTAKES TO AVOID:
-------------------------
1. Not tracking minimum remaining character
2. Popping too early (before all smaller chars processed)
3. Not handling remaining stack elements at end
4. Forgetting to decrease frequency count
5. Not understanding queue (s) vs stack (t) behavior

SIMILAR PROBLEMS:
-----------------
- LeetCode 316: Remove Duplicate Letters
- LeetCode 321: Create Maximum Number
- LeetCode 402: Remove K Digits
- LeetCode 1081: Smallest Subsequence of Distinct Characters
- LeetCode 496: Next Greater Element I

GREEDY + STACK PATTERN:
-----------------------
Use when you need to:
- Build lexicographically smallest/largest result
- Make local optimal choices
- Use stack for temporary storage
- Track remaining elements

This is a powerful pattern for string manipulation problems!
*/
