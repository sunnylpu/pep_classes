/*
Problem: Add Two Numbers
Link: https://leetcode.com/problems/add-two-numbers/
Difficulty: Medium

Description:
You are given two non-empty linked lists representing two non-negative integers.
The digits are stored in reverse order, and each of their nodes contains a
single digit. Add the two numbers and return the sum as a linked list.

You may assume the two numbers do not contain any leading zero, except the
number 0 itself.

Example 1:
Input: l1 = [2,4,3], l2 = [5,6,4]
Output: [7,0,8]
Explanation: 342 + 465 = 807.

Example 2:
Input: l1 = [0], l2 = [0]
Output: [0]

Example 3:
Input: l1 = [9,9,9,9,9,9,9], l2 = [9,9,9,9]
Output: [8,9,9,9,0,0,0,1]

================================================================================
HOW TO START THINKING (Sochna Kaise Shuru Karein)
================================================================================

STEP 1: UNDERSTAND THE PROBLEM
-------------------------------
- Do linked lists hain jo integers represent karte hain.
- Digits reverse order mein hain, matlab pehla node 'ones' place hai, next node
'tens' place hai, etc.
- Hamein dono numbers ko add karke result bhi wahi reverse order linked list
format mein return karna hai.

Example:
l1: 2 -> 4 -> 3 (So number is 342)
l2: 5 -> 6 -> 4 (So number is 465)
Sum: 342 + 465 = 807.
Result l1: 7 -> 0 -> 8 (Reverse of 807).

Iska matlab ham normal addition kar sakte hain jaise elementary school math mein
karte hain, right se left (ones -> tens -> hundreds). Kyuki list reverse mein
hai, hum list ke head se start karke aage badh sakte hain.

STEP 2: THINK ABOUT SIMPLE APPROACH (Brute Force)
--------------------------------------------------
Sabse pehle dimag mein aata hai:
- Dono lists ko traverse karo aur numbers extract kar lo (e.g., 342 aur 465).
- Phir unko add karo (807).
- Phir result ko wapas linked list mein convert karo.

Problem with this:
- Numbers linked list mein bohot bade ho sakte hain (upto 100 nodes). Standard
`int` ya `long long` mein fit nahi honge. Overflow issue aayega.
- Isliye humein digit-by-digit addition hi karna padega.

STEP 3: OBSERVE THE PATTERN
----------------------------
Key Observation:
- List ka pehla node least significant digit (LSD) hai.
- Ye wahi order hai jisme hum paper pe addition karte hain (right to left).
- Humein bas dono lists ke current nodes ko add karna hai, plus carry agar
pichle step se aaya ho.

Aha Moment! 💡
- Hum ek `dummy` node bana sakte hain aur uske aage result build karte jayenge.
- Ek `carry` variable maintain karenge jo initially 0 hoga.
- Loop tab tak chalega jab tak `l1` bacha hai, YA `l2` bacha hai, YA `carry`
bacha hai.
- Har step pe: `sum = (l1 ? l1->val : 0) + (l2 ? l2->val : 0) + carry`.
- New digit = `sum % 10`.
- New carry = `sum / 10`.

STEP 4: OPTIMAL APPROACH
-------------------------
1. Ek dummy node `dummy` aur ek `curr` pointer initialize karo.
2. `carry` = 0 initialize karo.
3. While loop chalao jab tak `l1 != NULL` ya `l2 != NULL` ya `carry != 0`:
    a. `sum` calculate karo: `carry + (l1 ki value agar hai) + (l2 ki value agar
hai)`. b. `carry` update karo: `sum / 10`. c. Naya node banao with value `sum %
10` aur `curr->next` mein jod do. d. `curr` ko aage badhao. e. `l1` aur `l2` ko
aage badhao agar woh NULL nahi hain.
4. Return `dummy->next`.

STEP 5: EDGE CASES SOCHNA
--------------------------
- Lists unequal length ki ho sakti hain (ek khatam ho gayi, doosri abhi baki
hai).
- Ek list empty ho sakti hai (but question says non-empty).
- Last mein carry bach sakta hai (e.g., 5 + 5 = 10 -> list [0, 1] banegi).
- Input [0] aur [0] ho sakti hain.

================================================================================
DRY RUN (Step-by-Step Execution)
================================================================================

Input: l1 = [2, 4, 3], l2 = [5, 6, 4]

Initial State:
--------------
dummy -> (0) -> NULL
curr -> dummy
carry = 0
l1 -> 2
l2 -> 5

Iteration 1:
------------
l1 val = 2, l2 val = 5
sum = 2 + 5 + 0 (carry) = 7
carry = 7 / 10 = 0
New node created with val 7.
dummy -> (0) -> [7]
curr moves to [7]
l1 moves to 4
l2 moves to 6

Iteration 2:
------------
l1 val = 4, l2 val = 6
sum = 4 + 6 + 0 (carry) = 10
carry = 10 / 10 = 1
New node created with val 0 (10 % 10).
dummy -> (0) -> [7] -> [0]
curr moves to [0]
l1 moves to 3
l2 moves to 4

Iteration 3:
------------
l1 val = 3, l2 val = 4
sum = 3 + 4 + 1 (carry) = 8
carry = 8 / 10 = 0
New node created with val 8.
dummy -> (0) -> [7] -> [0] -> [8]
curr moves to [8]
l1 moves to NULL
l2 moves to NULL

End of Loop:
------------
Both lists NULL, carry is 0. Loop ends.

Result:
-------
Return dummy->next which is [7, 0, 8]. Correct!

================================================================================
COMPLEXITY ANALYSIS
================================================================================

Time Complexity: O(max(N, M))
- Jahan N aur M lengths hain l1 aur l2 ki.
- Hum dono lists ko ek bar traverse karte hain.

Space Complexity: O(max(N, M))
- Result store karne ke liye nayi list banegi jiski length max(N, M) + 1 (agar
carry bacha to) ho sakti hai.
- Note: Agar output space count nahi karte toh O(1) auxiliary space hai (sirf
pointers aur carry variable).

*/

#include <iostream>
#include <vector>

using namespace std;

// Definition for singly-linked list.
struct ListNode {
  int val;
  ListNode *next;
  ListNode() : val(0), next(nullptr) {}
  ListNode(int x) : val(x), next(nullptr) {}
  ListNode(int x, ListNode *next) : val(x), next(next) {}
};

class Solution {
public:
  ListNode *addTwoNumbers(ListNode *l1, ListNode *l2) {
    ListNode *dummy = new ListNode(0); // Dummy node to simplify handling head
    ListNode *curr = dummy;
    int carry = 0;

    // Loop runs if either list has nodes or carry is non-zero
    while (l1 != nullptr || l2 != nullptr || carry != 0) {
      int x = (l1 != nullptr) ? l1->val : 0;
      int y = (l2 != nullptr) ? l2->val : 0;

      int sum = carry + x + y;
      carry = sum / 10;

      curr->next = new ListNode(sum % 10);
      curr = curr->next;

      if (l1 != nullptr)
        l1 = l1->next;
      if (l2 != nullptr)
        l2 = l2->next;
    }

    return dummy->next;
  }
};

// Helper function to print list
void printList(ListNode *head) {
  while (head != nullptr) {
    cout << head->val;
    if (head->next != nullptr)
      cout << " -> ";
    head = head->next;
  }
  cout << endl;
}

// Helper function to create list from vector
ListNode *createList(const vector<int> &nums) {
  ListNode *dummy = new ListNode(0);
  ListNode *curr = dummy;
  for (int num : nums) {
    curr->next = new ListNode(num);
    curr = curr->next;
  }
  return dummy->next;
}

int main() {
  Solution sol;

  // Test Case 1: [2,4,3] + [5,6,4] = [7,0,8]
  vector<int> nums1 = {2, 4, 3};
  vector<int> nums2 = {5, 6, 4};
  ListNode *l1 = createList(nums1);
  ListNode *l2 = createList(nums2);

  cout << "Test Case 1:" << endl;
  cout << "L1: ";
  printList(l1);
  cout << "L2: ";
  printList(l2);

  ListNode *result1 = sol.addTwoNumbers(l1, l2);
  cout << "Result: ";
  printList(result1);
  cout << "Expected: 7 -> 0 -> 8" << endl << endl;

  // Test Case 2: [0] + [0] = [0]
  l1 = createList({0});
  l2 = createList({0});

  cout << "Test Case 2:" << endl;
  cout << "L1: ";
  printList(l1);
  cout << "L2: ";
  printList(l2);

  ListNode *result2 = sol.addTwoNumbers(l1, l2);
  cout << "Result: ";
  printList(result2);
  cout << "Expected: 0" << endl << endl;

  // Test Case 3: [9,9,9,9,9,9,9] + [9,9,9,9] = [8,9,9,9,0,0,0,1]
  l1 = createList({9, 9, 9, 9, 9, 9, 9});
  l2 = createList({9, 9, 9, 9});

  cout << "Test Case 3:" << endl;
  cout << "L1: ";
  printList(l1);
  cout << "L2: ";
  printList(l2);

  ListNode *result3 = sol.addTwoNumbers(l1, l2);
  cout << "Result: ";
  printList(result3);
  cout << "Expected: 8 -> 9 -> 9 -> 9 -> 0 -> 0 -> 0 -> 1" << endl;

  return 0;
}

/*
KEY INSIGHTS:
-------------
1. Use a dummy node. This simplifies the code significantly because we don't
have to write special logic for the head of the result list.
2. The loop condition should be `l1 || l2 || carry`. This handles cases where
lists are different lengths AND cases where a carry is generated at the very
end.
3. Don't forget to update pointers `l1` and `l2` only if they are not NULL.

COMMON MISTAKES TO AVOID:
-------------------------
1. Forgetting to advance pointers `l1` and `l2` inside the loop (infinite loop).
2. Not checking for NULL before accessing `l1->val` or `l2->val` (segmentation
fault).
3. Forgetting the `carry` condition in the while loop (missing the last digit if
sum > 9).

SIMILAR PROBLEMS:
-----------------
- Multiply Strings
- Add Binary
- Sum of Two Integers
*/
