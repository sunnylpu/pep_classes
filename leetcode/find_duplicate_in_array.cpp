/*
Problem: Find Duplicate in Array (Coding Ninjas)

Problem Statement:
You are given an array 'ARR' of size 'N' containing integers.
Each integer is in the range [1, N-1].
There is exactly one integer value that appears at least twice in the array.
Your task is to find and return that duplicate integer.

Example 1:
Input: ARR = [1, 2, 3, 4, 4]
Output: 4

Example 2:
Input: ARR = [4, 2, 1, 3, 1]
Output: 1

Constraints:
- 2 <= N <= 10^5
- 1 <= ARR[i] <= N-1
- There is always exactly one duplicate element

================================================================================
THINKING PROCESS (Hinglish):
================================================================================

Yeh problem multiple tarike se solve ho sakta hai:

1. BRUTE FORCE APPROACH:
   - Har element ko baaki sabhi elements se compare karo
   - Agar koi match mile to wahi duplicate hai
   - Time: O(N²), Space: O(1)
   - Simple hai par slow hai large arrays ke liye

2. SORTING APPROACH:
   - Pehle array ko sort karo
   - Fir adjacent elements ko compare karo
   - Jo bhi do consecutive elements same honge, wahi duplicate hai
   - Time: O(N log N), Space: O(1)
   - Better than brute force

3. HASH SET APPROACH:
   - Ek set maintain karo jo visited elements track kare
   - Jab bhi koi element pehle se set mein ho, wahi duplicate hai
   - Time: O(N), Space: O(N)
   - Fast hai par extra space use karta hai

4. FREQUENCY ARRAY APPROACH:
   - Kyunki elements 1 se N-1 range mein hain
   - Ek frequency array bana sakte hain
   - Jo element ki frequency > 1 ho, wahi duplicate hai
   - Time: O(N), Space: O(N)

5. OPTIMAL APPROACH (Array as HashMap):
   - Array ke elements ko index ki tarah use karo
   - Har element ko negative mark karo jab visit karo
   - Agar koi element already negative hai, to uska index duplicate hai
   - Time: O(N), Space: O(1)
   - Best approach for this problem!

6. FLOYD'S CYCLE DETECTION (Advanced):
   - Array ko linked list ki tarah treat karo
   - Slow aur fast pointer use karke cycle detect karo
   - Time: O(N), Space: O(1)
   - Most optimal but thoda complex

================================================================================
DRY RUN:
================================================================================

Example: ARR = [1, 3, 4, 2, 2]

APPROACH 3 (Hash Set) - Step by Step:

Initial: ARR = [1, 3, 4, 2, 2]
         set = {}

Step 1: i=0, element=1
        - 1 set mein nahi hai
        - set mein add karo: set = {1}

Step 2: i=1, element=3
        - 3 set mein nahi hai
        - set mein add karo: set = {1, 3}

Step 3: i=2, element=4
        - 4 set mein nahi hai
        - set mein add karo: set = {1, 3, 4}

Step 4: i=3, element=2
        - 2 set mein nahi hai
        - set mein add karo: set = {1, 3, 4, 2}

Step 5: i=4, element=2
        - 2 set mein PEHLE SE HAI! ✓
        - Return 2

Answer: 2

---

APPROACH 5 (Optimal - Array as HashMap) - Step by Step:

Initial: ARR = [1, 3, 4, 2, 2]
         index: 0  1  2  3  4

Step 1: i=0, element=1
        - Index 1 par jao: ARR[1] = 3 (positive)
        - ARR[1] ko negative karo: ARR[1] = -3
        - ARR = [1, -3, 4, 2, 2]

Step 2: i=1, element=-3 (absolute value = 3)
        - Index 3 par jao: ARR[3] = 2 (positive)
        - ARR[3] ko negative karo: ARR[3] = -2
        - ARR = [1, -3, 4, -2, 2]

Step 3: i=2, element=4
        - Index 4 par jao: ARR[4] = 2 (positive)
        - ARR[4] ko negative karo: ARR[4] = -2
        - ARR = [1, -3, 4, -2, -2]

Step 4: i=3, element=-2 (absolute value = 2)
        - Index 2 par jao: ARR[2] = 4 (positive)
        - ARR[2] ko negative karo: ARR[2] = -4
        - ARR = [1, -3, -4, -2, -2]

Step 5: i=4, element=-2 (absolute value = 2)
        - Index 2 par jao: ARR[2] = -4 (ALREADY NEGATIVE!) ✓
        - Matlab 2 duplicate hai
        - Return 2

Answer: 2

================================================================================
*/

#include <bits/stdc++.h>
using namespace std;

// ============================================================================
// APPROACH 1: Brute Force
// Time Complexity: O(N²)
// Space Complexity: O(1)
// ============================================================================
int findDuplicate_BruteForce(vector<int> &arr, int n) {
  for (int i = 0; i < n; i++) {
    for (int j = i + 1; j < n; j++) {
      if (arr[i] == arr[j]) {
        return arr[i];
      }
    }
  }
  return -1;
}

// ============================================================================
// APPROACH 2: Sorting
// Time Complexity: O(N log N)
// Space Complexity: O(1)
// ============================================================================
int findDuplicate_Sorting(vector<int> &arr, int n) {
  sort(arr.begin(), arr.end());

  for (int i = 0; i < n - 1; i++) {
    if (arr[i] == arr[i + 1]) {
      return arr[i];
    }
  }
  return -1;
}

// ============================================================================
// APPROACH 3: Hash Set (Unordered Set)
// Time Complexity: O(N)
// Space Complexity: O(N)
// ============================================================================
int findDuplicate_HashSet(vector<int> &arr, int n) {
  unordered_set<int> seen;

  for (int i = 0; i < n; i++) {
    if (seen.find(arr[i]) != seen.end()) {
      // Element already exists in set
      return arr[i];
    }
    seen.insert(arr[i]);
  }
  return -1;
}

// ============================================================================
// APPROACH 4: Frequency Array
// Time Complexity: O(N)
// Space Complexity: O(N)
// ============================================================================
int findDuplicate_FrequencyArray(vector<int> &arr, int n) {
  vector<int> freq(n, 0);

  for (int i = 0; i < n; i++) {
    freq[arr[i]]++;
    if (freq[arr[i]] > 1) {
      return arr[i];
    }
  }
  return -1;
}

// ============================================================================
// APPROACH 5: Optimal - Array as HashMap (Marking Visited)
// Time Complexity: O(N)
// Space Complexity: O(1)
// ============================================================================
int findDuplicate_Optimal(vector<int> &arr, int n) {
  for (int i = 0; i < n; i++) {
    int index = abs(arr[i]);

    // Check if already visited (negative means visited)
    if (arr[index] < 0) {
      return index;
    }

    // Mark as visited by making it negative
    arr[index] = -arr[index];
  }
  return -1;
}

// ============================================================================
// APPROACH 6: Floyd's Cycle Detection (Tortoise and Hare)
// Time Complexity: O(N)
// Space Complexity: O(1)
// ============================================================================
int findDuplicate_FloydCycle(vector<int> &arr, int n) {
  // Phase 1: Find intersection point in the cycle
  int slow = arr[0];
  int fast = arr[0];

  do {
    slow = arr[slow];
    fast = arr[arr[fast]];
  } while (slow != fast);

  // Phase 2: Find the entrance to the cycle (duplicate number)
  slow = arr[0];
  while (slow != fast) {
    slow = arr[slow];
    fast = arr[fast];
  }

  return slow;
}

// ============================================================================
// MAIN FUNCTION - Coding Ninjas Format
// ============================================================================
int findDuplicate(vector<int> &arr, int n) {
  // Using Optimal Approach (Array as HashMap)
  // Note: This modifies the original array
  // If you cannot modify array, use Hash Set approach

  return findDuplicate_Optimal(arr, n);

  // Alternatively, use Floyd's Cycle Detection (doesn't modify array)
  // return findDuplicate_FloydCycle(arr, n);
}

// ============================================================================
// TESTING
// ============================================================================
int main() {
  // Test Case 1
  vector<int> arr1 = {1, 2, 3, 4, 4};
  cout << "Test 1: " << findDuplicate(arr1, 5) << endl; // Output: 4

  // Test Case 2
  vector<int> arr2 = {4, 2, 1, 3, 1};
  cout << "Test 2: " << findDuplicate(arr2, 5) << endl; // Output: 1

  // Test Case 3
  vector<int> arr3 = {1, 3, 4, 2, 2};
  cout << "Test 3: " << findDuplicate(arr3, 5) << endl; // Output: 2

  return 0;
}

/*
================================================================================
COMPLEXITY ANALYSIS:
================================================================================

APPROACH 1 (Brute Force):
- Time Complexity: O(N²) - Nested loops
- Space Complexity: O(1) - No extra space
- Pros: Simple to understand
- Cons: Very slow for large inputs

APPROACH 2 (Sorting):
- Time Complexity: O(N log N) - Sorting dominates
- Space Complexity: O(1) - In-place sorting
- Pros: Better than brute force
- Cons: Modifies original array, still not optimal

APPROACH 3 (Hash Set):
- Time Complexity: O(N) - Single pass
- Space Complexity: O(N) - Set storage
- Pros: Fast, doesn't modify array
- Cons: Uses extra space

APPROACH 4 (Frequency Array):
- Time Complexity: O(N) - Single pass
- Space Complexity: O(N) - Frequency array
- Pros: Fast, simple logic
- Cons: Uses extra space

APPROACH 5 (Optimal - Array as HashMap):
- Time Complexity: O(N) - Single pass
- Space Complexity: O(1) - No extra space
- Pros: Fastest with no extra space
- Cons: Modifies original array

APPROACH 6 (Floyd's Cycle Detection):
- Time Complexity: O(N) - Two passes
- Space Complexity: O(1) - No extra space
- Pros: Optimal, doesn't modify array
- Cons: Slightly complex to understand

================================================================================
BEST APPROACH:
================================================================================
For Coding Ninjas, if array modification is allowed → Use Approach 5
If array cannot be modified → Use Approach 6 (Floyd's Cycle Detection)

Both are O(N) time and O(1) space - OPTIMAL!
================================================================================
*/
