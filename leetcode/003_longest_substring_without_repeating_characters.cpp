/*
Problem: Longest Substring Without Repeating Characters
Link:
https://leetcode.com/problems/longest-substring-without-repeating-characters/
Difficulty: Medium

Description:
Given a string s, find the length of the longest substring without repeating
characters.

Example:
Input: s = "abcabcbb"
Output: 3
Explanation: The answer is "abc", with the length of 3.

Time Complexity: O(n)
Space Complexity: O(min(m,n)) where m is charset size
*/

#include <iostream>
#include <string>
#include <unordered_set>
using namespace std;

class Solution {
public:
  int lengthOfLongestSubstring(string s) {
    unordered_set<char> charSet;
    int left = 0;
    int maxLen = 0;

    for (int right = 0; right < s.length(); right++) {
      while (charSet.find(s[right]) != charSet.end()) {
        charSet.erase(s[left]);
        left++;
      }

      charSet.insert(s[right]);
      maxLen = max(maxLen, right - left + 1);
    }

    return maxLen;
  }
};

int main() {
  Solution sol;

  vector<string> testCases = {"abcabcbb", "bbbbb", "pwwkew", "dvdf"};

  for (string s : testCases) {
    cout << "\"" << s << "\" -> " << sol.lengthOfLongestSubstring(s) << endl;
  }

  return 0;
}
