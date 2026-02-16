/*
Problem: Valid Parentheses
Link: https://leetcode.com/problems/valid-parentheses/
Difficulty: Easy

Description:
Given a string s containing just the characters '(', ')', '{', '}', '[' and ']',
determine if the input string is valid.

An input string is valid if:
1. Open brackets must be closed by the same type of brackets.
2. Open brackets must be closed in the correct order.
3. Every close bracket has a corresponding open bracket of the same type.

Example 1:
Input: s = "()"
Output: true

Example 2:
Input: s = "()[]{}"
Output: true

Example 3:
Input: s = "(]"
Output: false

Example 4:
Input: s = "([)]"
Output: false

Example 5:
Input: s = "{[]}"
Output: true

================================================================================
HOW TO START THINKING (Sochna Kaise Shuru Karein)
================================================================================

STEP 1: UNDERSTAND THE PROBLEM
-------------------------------
- String diya gaya hai sirf brackets ka: ( ) { } [ ]
- Check karna hai ki brackets properly matched hain ya nahi
- Rules:
  1. Har opening bracket ka corresponding closing bracket hona chahiye
  2. Correct order mein close hona chahiye
  3. Same type ka bracket match hona chahiye

Example samajhte hain:
"()" → Valid (opening ( matches closing ))
"([)]" → Invalid ([ opens but ) closes first - wrong order)
"{[]}" → Valid (proper nesting)

STEP 2: THINK ABOUT SIMPLE APPROACH (Brute Force)
--------------------------------------------------
Sabse pehle dimag mein aata hai:

Approach: Count brackets?
- Count opening and closing brackets
- Check if equal

Problem:
"([)]" → 2 opening, 2 closing, but INVALID!
Order matters! Simple counting won't work.

STEP 3: OBSERVE THE PATTERN
----------------------------
Key Observations:
1. Last opened bracket should be first closed (LIFO - Last In First Out)
2. LIFO → Stack data structure!
3. Jab opening bracket mile → push to stack
4. Jab closing bracket mile → check if matches stack top

Aha Moment! 💡
- Stack perfect hai is problem ke liye
- Opening brackets ko stack mein push karo
- Closing bracket aaye toh:
  - Stack empty? Invalid (no matching opening)
  - Stack top matches? Pop it (valid pair)
  - Stack top doesn't match? Invalid (wrong type)
- End mein stack empty hona chahiye (all matched)

STEP 4: STACK APPROACH (OPTIMAL)
---------------------------------
Optimal approach using Stack:

1. Create empty stack
2. For each character in string:
   - If opening bracket ( { [ → push to stack
   - If closing bracket ) } ]:
     a. If stack empty → return false (no matching opening)
     b. If stack top matches → pop (valid pair found)
     c. If stack top doesn't match → return false (wrong type)
3. After loop, check if stack is empty
   - Empty → true (all matched)
   - Not empty → false (unmatched opening brackets)

Why Stack?
- LIFO property matches bracket matching
- Most recent opening should match first closing
- Natural fit for nested structures

STEP 5: EDGE CASES SOCHNA
--------------------------
- Empty string: "" → true (no brackets to match)
- Only opening: "(((" → false (no closing)
- Only closing: ")))" → false (no opening)
- Wrong order: "([)]" → false
- Mismatched type: "(]" → false
- Proper nesting: "{[]}" → true
- Odd length: "(" → false (can't be valid)

================================================================================
DRY RUN (Step-by-Step Execution)
================================================================================

Example 1: s = "{[]}"

Initialize:
stack = []

i = 0: char = '{'
-----------------
'{' is opening bracket
Push to stack

stack = ['{']

i = 1: char = '['
-----------------
'[' is opening bracket
Push to stack

stack = ['{', '[']

i = 2: char = ']'
-----------------
']' is closing bracket
Stack not empty ✓
Stack top = '['
'[' matches ']'? Yes! ✓
Pop from stack

stack = ['{']

i = 3: char = '}'
-----------------
'}' is closing bracket
Stack not empty ✓
Stack top = '{'
'{' matches '}'? Yes! ✓
Pop from stack

stack = []

End of string:
--------------
Stack is empty? Yes! ✓
Return: true ✓

================================================================================
ANOTHER DRY RUN: s = "([)]"
================================================================================

Initialize:
stack = []

i = 0: char = '('
-----------------
'(' is opening bracket
Push to stack

stack = ['(']

i = 1: char = '['
-----------------
'[' is opening bracket
Push to stack

stack = ['(', '[']

i = 2: char = ')'
-----------------
')' is closing bracket
Stack not empty ✓
Stack top = '['
'[' matches ')'? NO! ✗
Return: false ✗

Explanation: '[' was opened last, so it should close first
But ')' came, which doesn't match '['
This is invalid!

================================================================================
VISUAL REPRESENTATION
================================================================================

Example: "{[]}"

Step-by-step stack visualization:

Input: { [ ] }
       ↓

Step 1: See '{'
Stack: ['{']
       ↑ top

Step 2: See '['
Stack: ['{', '[']
            ↑ top

Step 3: See ']'
Matches '[' at top? Yes!
Pop '['
Stack: ['{']
       ↑ top

Step 4: See '}'
Matches '{' at top? Yes!
Pop '{'
Stack: []

Stack empty → Valid! ✓

Counter Example: "([)]"

Input: ( [ ) ]
       ↓

Stack: ['(']
Stack: ['(', '[']
See ')' but top is '[' → Mismatch! ✗

Pattern:
--------
Opening brackets: Push to stack
Closing brackets: Must match stack top

Matching pairs:
( ↔ )
{ ↔ }
[ ↔ ]

================================================================================
WHY STACK IS PERFECT FOR THIS
================================================================================

Bracket matching is inherently LIFO:
- Last opened must be first closed
- Nested structure

Example of nesting:
{  [  (  )  ]  }
↑  ↑  ↑  ↑  ↑  ↑
1  2  3  3  2  1

Opening order: { [ (
Closing order: ) ] }  (reverse!)

Stack naturally handles this:
Push: { [ (
Pop:  ( ] }  (LIFO - reverse order)

Time Complexity: O(n)
- Single pass through string
- Each character processed once
- Push/pop operations are O(1)

Space Complexity: O(n)
- Stack can have at most n/2 elements
- Worst case: all opening brackets
- Example: "(((((" → stack size = 5
*/

#include <iostream>
#include <stack>
#include <string>
using namespace std;

class Solution {
public:
  bool isValid(string s) {
    stack<char> st;

    for (char c : s) {
      // If opening bracket, push to stack
      if (c == '(' || c == '{' || c == '[') {
        st.push(c);
      }
      // If closing bracket
      else {
        // Check if stack is empty (no matching opening)
        if (st.empty()) {
          return false;
        }

        char top = st.top();

        // Check if brackets match
        if ((c == ')' && top == '(') || (c == '}' && top == '{') ||
            (c == ']' && top == '[')) {
          st.pop(); // Valid pair, remove from stack
        } else {
          return false; // Mismatch
        }
      }
    }

    // Stack should be empty (all brackets matched)
    return st.empty();
  }
};

int main() {
  Solution sol;

  // Test case 1
  cout << "Test 1: s = \"()\"" << endl;
  cout << "Output: " << (sol.isValid("()") ? "true" : "false") << endl;
  cout << "Expected: true" << endl << endl;

  // Test case 2
  cout << "Test 2: s = \"()[]{}\"" << endl;
  cout << "Output: " << (sol.isValid("()[]{}") ? "true" : "false") << endl;
  cout << "Expected: true" << endl << endl;

  // Test case 3
  cout << "Test 3: s = \"(]\"" << endl;
  cout << "Output: " << (sol.isValid("(]") ? "true" : "false") << endl;
  cout << "Expected: false (mismatched types)" << endl << endl;

  // Test case 4
  cout << "Test 4: s = \"([)]\"" << endl;
  cout << "Output: " << (sol.isValid("([)]") ? "true" : "false") << endl;
  cout << "Expected: false (wrong order)" << endl << endl;

  // Test case 5
  cout << "Test 5: s = \"{[]}\"" << endl;
  cout << "Output: " << (sol.isValid("{[]}") ? "true" : "false") << endl;
  cout << "Expected: true (proper nesting)" << endl << endl;

  // Test case 6
  cout << "Test 6: s = \"(((\"" << endl;
  cout << "Output: " << (sol.isValid("(((") ? "true" : "false") << endl;
  cout << "Expected: false (unmatched opening)" << endl << endl;

  // Test case 7
  cout << "Test 7: s = \"))}\"" << endl;
  cout << "Output: " << (sol.isValid("))}") ? "true" : "false") << endl;
  cout << "Expected: false (no opening brackets)" << endl;

  return 0;
}

/*
KEY INSIGHTS:
-------------
1. Stack is perfect for LIFO (Last In First Out) problems
2. Bracket matching is inherently LIFO
3. Opening brackets → push
4. Closing brackets → check and pop
5. Final stack must be empty

COMMON MISTAKES TO AVOID:
-------------------------
1. Not checking if stack is empty before accessing top
2. Forgetting to check if stack is empty at the end
3. Only counting brackets (order matters!)
4. Not handling all three bracket types
5. Confusing opening and closing brackets

SIMILAR PROBLEMS:
-----------------
- LeetCode 22: Generate Parentheses
- LeetCode 32: Longest Valid Parentheses
- LeetCode 301: Remove Invalid Parentheses
- LeetCode 921: Minimum Add to Make Parentheses Valid
- LeetCode 1021: Remove Outermost Parentheses

STACK PATTERN FOR MATCHING:
---------------------------
Use stack when you need to match:
- Parentheses/brackets
- Opening and closing tags (HTML/XML)
- Nested structures
- LIFO order validation

Template:
1. Push opening elements
2. For closing elements:
   - Check if stack empty
   - Check if top matches
   - Pop if valid
3. Check if stack empty at end
*/
