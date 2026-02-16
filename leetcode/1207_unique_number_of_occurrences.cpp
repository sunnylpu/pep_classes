/*
Problem: Unique Number of Occurrences
Link: https://leetcode.com/problems/unique-number-of-occurrences/
Difficulty: Easy

Description:
Given an array of integers arr, return true if the number of occurrences of each
value in the array is unique or false otherwise.

Example 1:
Input: arr = [1,2,2,1,1,3]
Output: true
Explanation: The value 1 has 3 occurrences, 2 has 2 and 3 has 1.
No two values have the same number of occurrences.

Example 2:
Input: arr = [1,2]
Output: false
Explanation: Both 1 and 2 have 1 occurrence.

Example 3:
Input: arr = [-3,0,1,-3,1,1,1,-3,10,0]
Output: true

================================================================================
HOW TO START THINKING (Sochna Kaise Shuru Karein)
================================================================================

STEP 1: UNDERSTAND THE PROBLEM
-------------------------------
- Array diya gaya hai integers ka
- Har value kitni baar aati hai (frequency/occurrence) count karna hai
- Check karna hai: Kya saari frequencies UNIQUE hain?
- Agar unique hain → true, otherwise → false

Example samajhte hain:
arr = [1, 2, 2, 1, 1, 3]

Frequency count:
- 1 appears 3 times
- 2 appears 2 times
- 3 appears 1 time

Frequencies: [3, 2, 1]
Are they unique? Yes! (no duplicates)
Answer: true ✓

Counter example:
arr = [1, 2]
- 1 appears 1 time
- 2 appears 1 time

Frequencies: [1, 1]
Are they unique? No! (both have frequency 1)
Answer: false ✓

STEP 2: THINK ABOUT SIMPLE APPROACH (Brute Force)
--------------------------------------------------
Sabse pehle dimag mein aata hai:

Approach: Count frequencies, then check duplicates
1. Har element ki frequency count karo
2. Saari frequencies ko ek list mein store karo
3. List mein duplicates check karo (nested loops)

Pseudocode:
freq_map = count frequencies
freq_list = []
for each value in freq_map:
    freq_list.add(freq_map[value])

for i in freq_list:
    for j in freq_list (j != i):
        if freq_list[i] == freq_list[j]:
            return false
return true

Problem with this:
- Frequency check: O(n) ✓ (good)
- Duplicate check: O(k²) where k = unique elements
- Can be optimized!

STEP 3: OBSERVE THE PATTERN
----------------------------
Key Observations:
1. Hume frequencies count karni hain → Hash Map
2. Hume unique check karna hai → Set use kar sakte hain!
3. Set automatically duplicates remove karta hai

Aha Moment! 💡
- Step 1: Hash map se frequencies count karo
- Step 2: Frequencies ko set mein daalo
- Step 3: Set size == Map size?
  - Agar equal: All frequencies unique → true
  - Agar not equal: Some frequencies duplicate → false

Why this works?
- Map size = number of unique elements
- Set size = number of unique frequencies
- If equal: har element ki unique frequency hai

STEP 4: HASH MAP + SET APPROACH (OPTIMAL)
------------------------------------------
Optimal approach:

1. Create frequency map: {element → count}
2. Extract all frequencies
3. Put frequencies in set (removes duplicates)
4. Compare: set.size() == map.size()

Example:
arr = [1, 2, 2, 1, 1, 3]

Step 1: Frequency map
{1: 3, 2: 2, 3: 1}
Map size = 3

Step 2: Extract frequencies
[3, 2, 1]

Step 3: Put in set
{3, 2, 1}
Set size = 3

Step 4: Compare
Set size (3) == Map size (3) → true ✓

STEP 5: EDGE CASES SOCHNA
--------------------------
- Single element: [1] → true (frequency 1 is unique)
- All same: [1,1,1] → true (only one frequency: 3)
- All different: [1,2,3] → false (all have frequency 1)
- Negative numbers: [-3,0,1] → works same way
- Two elements same frequency: [1,2] → false

================================================================================
DRY RUN (Step-by-Step Execution)
================================================================================

Example: arr = [1, 2, 2, 1, 1, 3]

Step 1: Count Frequencies
--------------------------
Traverse array and build frequency map:

i=0: arr[0]=1 → freq_map = {1: 1}
i=1: arr[1]=2 → freq_map = {1: 1, 2: 1}
i=2: arr[2]=2 → freq_map = {1: 1, 2: 2}
i=3: arr[3]=1 → freq_map = {1: 2, 2: 2}
i=4: arr[4]=1 → freq_map = {1: 3, 2: 2}
i=5: arr[5]=3 → freq_map = {1: 3, 2: 2, 3: 1}

Final frequency map:
{
  1 → 3,
  2 → 2,
  3 → 1
}

Map size = 3 (three unique elements)

Step 2: Extract Frequencies
----------------------------
From map values: [3, 2, 1]

Step 3: Create Set from Frequencies
------------------------------------
freq_set = {}

Add 3 → freq_set = {3}
Add 2 → freq_set = {3, 2}
Add 1 → freq_set = {3, 2, 1}

Set size = 3 (three unique frequencies)

Step 4: Compare Sizes
----------------------
Map size = 3
Set size = 3

3 == 3 → true ✓

All frequencies are unique!

================================================================================
ANOTHER DRY RUN: arr = [1, 2]
================================================================================

Step 1: Count Frequencies
--------------------------
i=0: arr[0]=1 → freq_map = {1: 1}
i=1: arr[1]=2 → freq_map = {1: 1, 2: 1}

Final frequency map:
{
  1 → 1,
  2 → 1
}

Map size = 2

Step 2: Extract Frequencies
----------------------------
From map values: [1, 1]

Step 3: Create Set
------------------
freq_set = {}

Add 1 → freq_set = {1}
Add 1 → already exists → freq_set = {1}

Set size = 1 (only one unique frequency)

Step 4: Compare
---------------
Map size = 2
Set size = 1

2 ≠ 1 → false ✓

Frequencies are NOT unique (both elements have frequency 1)

================================================================================
VISUAL REPRESENTATION
================================================================================

Example: [1, 2, 2, 1, 1, 3]

Element → Frequency:
1 → |||      (3 occurrences)
2 → ||       (2 occurrences)
3 → |        (1 occurrence)

Frequencies: {3, 2, 1}
All different? YES ✓ → true

Counter Example: [1, 2]

Element → Frequency:
1 → |        (1 occurrence)
2 → |        (1 occurrence)

Frequencies: {1, 1}
All different? NO ✗ → false

Pattern:
--------
Unique frequencies = Set size == Map size
Duplicate frequencies = Set size < Map size

================================================================================
WHY SET SIZE vs MAP SIZE?
================================================================================

Map stores: element → frequency
- Map size = number of unique elements

Set stores: unique frequencies
- Set size = number of unique frequency values

If all frequencies are unique:
- Each element has different frequency
- Set size = Map size

If some frequencies are duplicate:
- Multiple elements have same frequency
- Set removes duplicates
- Set size < Map size

Example:
Map: {1→3, 2→2, 3→1}  size=3
Set: {3, 2, 1}        size=3
Equal → All unique ✓

Map: {1→1, 2→1}       size=2
Set: {1}              size=1
Not equal → Duplicates exist ✗

Time Complexity: O(n)
- Building frequency map: O(n)
- Creating set from map values: O(k) where k ≤ n
- Total: O(n)

Space Complexity: O(n)
- Frequency map: O(k) where k = unique elements
- Frequency set: O(k)
- Total: O(n) worst case
*/

#include <iostream>
#include <unordered_map>
#include <unordered_set>
#include <vector>
using namespace std;

class Solution {
public:
  bool uniqueOccurrences(vector<int> &arr) {
    // Step 1: Count frequency of each element
    unordered_map<int, int> freq_map;
    for (int num : arr) {
      freq_map[num]++;
    }

    // Step 2: Store all frequencies in a set
    unordered_set<int> freq_set;
    for (auto &pair : freq_map) {
      freq_set.insert(pair.second);
    }

    // Step 3: Compare sizes
    // If all frequencies are unique, set size == map size
    return freq_set.size() == freq_map.size();
  }
};

void printArray(vector<int> &arr) {
  cout << "[";
  for (int i = 0; i < arr.size(); i++) {
    cout << arr[i];
    if (i < arr.size() - 1)
      cout << ",";
  }
  cout << "]";
}

int main() {
  Solution sol;

  // Test case 1
  cout << "Test 1: arr = [1,2,2,1,1,3]" << endl;
  vector<int> arr1 = {1, 2, 2, 1, 1, 3};
  cout << "Input: ";
  printArray(arr1);
  cout << endl;
  cout << "Output: " << (sol.uniqueOccurrences(arr1) ? "true" : "false")
       << endl;
  cout << "Expected: true" << endl;
  cout << "Explanation: 1 has 3 occurrences, 2 has 2, 3 has 1" << endl << endl;

  // Test case 2
  cout << "Test 2: arr = [1,2]" << endl;
  vector<int> arr2 = {1, 2};
  cout << "Input: ";
  printArray(arr2);
  cout << endl;
  cout << "Output: " << (sol.uniqueOccurrences(arr2) ? "true" : "false")
       << endl;
  cout << "Expected: false" << endl;
  cout << "Explanation: Both have 1 occurrence" << endl << endl;

  // Test case 3
  cout << "Test 3: arr = [-3,0,1,-3,1,1,1,-3,10,0]" << endl;
  vector<int> arr3 = {-3, 0, 1, -3, 1, 1, 1, -3, 10, 0};
  cout << "Input: ";
  printArray(arr3);
  cout << endl;
  cout << "Output: " << (sol.uniqueOccurrences(arr3) ? "true" : "false")
       << endl;
  cout << "Expected: true" << endl << endl;

  // Test case 4 - All same
  cout << "Test 4: arr = [5,5,5,5]" << endl;
  vector<int> arr4 = {5, 5, 5, 5};
  cout << "Input: ";
  printArray(arr4);
  cout << endl;
  cout << "Output: " << (sol.uniqueOccurrences(arr4) ? "true" : "false")
       << endl;
  cout << "Expected: true (only one frequency: 4)" << endl << endl;

  // Test case 5 - All different
  cout << "Test 5: arr = [1,2,3,4]" << endl;
  vector<int> arr5 = {1, 2, 3, 4};
  cout << "Input: ";
  printArray(arr5);
  cout << endl;
  cout << "Output: " << (sol.uniqueOccurrences(arr5) ? "true" : "false")
       << endl;
  cout << "Expected: false (all have frequency 1)" << endl;

  return 0;
}

/*
KEY INSIGHTS:
-------------
1. Frequency counting → Hash Map
2. Uniqueness checking → Set (automatically removes duplicates)
3. Compare sizes: set.size() == map.size()
4. Set size < Map size means duplicate frequencies exist
5. Simple and elegant O(n) solution

COMMON MISTAKES TO AVOID:
-------------------------
1. Forgetting to handle negative numbers (they work fine!)
2. Using nested loops to check duplicates (O(k²) instead of O(k))
3. Not using set for uniqueness check
4. Confusing element count with frequency count
5. Forgetting edge cases (single element, all same, all different)

SIMILAR PROBLEMS:
-----------------
- LeetCode 1: Two Sum (hash map usage)
- LeetCode 217: Contains Duplicate (set for uniqueness)
- LeetCode 387: First Unique Character in a String
- LeetCode 451: Sort Characters By Frequency
- LeetCode 1512: Number of Good Pairs

HASH MAP + SET PATTERN:
-----------------------
This is a common pattern:
1. Use Hash Map to count/group
2. Use Set to check uniqueness
3. Compare sizes or check membership

Applications:
- Frequency analysis
- Duplicate detection
- Uniqueness verification
*/
