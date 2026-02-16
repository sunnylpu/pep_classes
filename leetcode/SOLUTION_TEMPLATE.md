# LeetCode Solution Template

Use this template for all future LeetCode problems.

## File Structure

```cpp
/*
Problem: [Problem Name]
Link: https://leetcode.com/problems/[problem-slug]/
Difficulty: [Easy/Medium/Hard]

Description:
[Problem description from LeetCode]

Example:
Input: [example input]
Output: [example output]
Explanation: [why this is the answer]

================================================================================
HOW TO START THINKING (Sochna Kaise Shuru Karein)
================================================================================

STEP 1: UNDERSTAND THE PROBLEM
-------------------------------
- [What is given?]
- [What do we need to find?]
- [Any constraints?]
- [Pattern recognition]

STEP 2: THINK ABOUT SIMPLE APPROACH (Brute Force)
--------------------------------------------------
Sabse pehle dimag mein aata hai:
- [Simple/naive approach]
- [How would you solve it manually?]

Problem with this:
- Time Complexity: [O(?)]
- Space Complexity: [O(?)]
- [Why is this not optimal?]

STEP 3: OBSERVE THE PATTERN
----------------------------
Key Observation:
- [What pattern do you see?]
- [Is data sorted? Any special property?]
- [Similar to which known problem?]

Aha Moment! 💡
- [The key insight that leads to optimal solution]
- [Which algorithm/data structure to use?]

STEP 4: OPTIMAL APPROACH
-------------------------
[Explain the optimal approach step by step]

1. [Step 1]
2. [Step 2]
3. [Step 3]
...

STEP 5: EDGE CASES SOCHNA
--------------------------
- [Edge case 1]
- [Edge case 2]
- [Edge case 3]

================================================================================
DRY RUN (Step-by-Step Execution)
================================================================================

Example: [input]
[Visual representation if helpful]

Initial State:
--------------
[Initial variable values]

Iteration 1:
------------
[What happens in first iteration]
[Variable changes]

Iteration 2:
------------
[What happens in second iteration]
[Variable changes]

...

Final Result:
-------------
Answer: [result] ✓

================================================================================
COMPLEXITY ANALYSIS
================================================================================

Time Complexity: O(?)
- [Explain why]

Space Complexity: O(?)
- [Explain why]

*/

#include <iostream>
#include <vector>
// [Add other required headers]
using namespace std;

class Solution {
public:
    // [Your solution here]
};

int main() {
    Solution sol;
    
    // Test cases
    // [Add test cases with expected outputs]
    
    return 0;
}

/*
KEY INSIGHTS:
-------------
1. [Key insight 1]
2. [Key insight 2]
3. [Key insight 3]

COMMON MISTAKES TO AVOID:
-------------------------
1. [Mistake 1]
2. [Mistake 2]

SIMILAR PROBLEMS:
-----------------
- [Related LeetCode problem 1]
- [Related LeetCode problem 2]
*/
```

## Guidelines

### Thinking Process Section
- **Always start with brute force** - Show the simple approach first
- **Explain in Hinglish** - Mix of Hindi and English for better understanding
- **Show the "Aha moment"** - The key insight that leads to optimal solution
- **List edge cases** - Think about boundary conditions

### Dry Run Section
- **Use actual examples** - Take example from problem or create simple one
- **Show each iteration** - Step-by-step variable changes
- **Visual representation** - Use ASCII art if helpful (arrays, trees, etc.)
- **Track all variables** - Show how values change

### Code Section
- **Clean and readable** - Proper variable names
- **Comments where needed** - Explain tricky parts
- **Test cases in main()** - Multiple test cases including edge cases

### Additional Sections
- **Key Insights** - Main takeaways
- **Common Mistakes** - What to avoid
- **Similar Problems** - Related LeetCode problems for practice

## Example Patterns

### For Array Problems:
```
Dry Run Example:
arr = [1, 2, 3, 4, 5]
       ↑           ↑
      left       right
```

### For Tree Problems:
```
Tree Structure:
      1
     / \
    2   3
   / \
  4   5
```

### For String Problems:
```
s = "abcabc"
     ↑     ↑
    left  right
```
