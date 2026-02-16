/*
Problem: Best Time to Buy and Sell Stock
Link: https://leetcode.com/problems/best-time-to-buy-and-sell-stock/
Difficulty: Easy

Description:
You are given an array prices where prices[i] is the price of a given stock on
the ith day. You want to maximize your profit by choosing a single day to buy
one stock and choosing a different day in the future to sell that stock.

Example:
Input: prices = [7,1,5,3,6,4]
Output: 5
Explanation: Buy on day 2 (price = 1) and sell on day 5 (price = 6), profit =
6-1 = 5.

Time Complexity: O(n)
Space Complexity: O(1)
*/

#include <climits>
#include <iostream>
#include <vector>
using namespace std;

class Solution {
public:
  int maxProfit(vector<int> &prices) {
    int minPrice = INT_MAX;
    int maxProfit = 0;

    for (int price : prices) {
      minPrice = min(minPrice, price);
      maxProfit = max(maxProfit, price - minPrice);
    }

    return maxProfit;
  }
};

int main() {
  Solution sol;

  vector<int> prices = {7, 1, 5, 3, 6, 4};

  cout << "Prices: ";
  for (int p : prices)
    cout << p << " ";
  cout << endl;

  cout << "Max Profit: " << sol.maxProfit(prices) << endl;

  return 0;
}
