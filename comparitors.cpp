#include <algorithm>
#include <functional>
#include <iostream>
#include <queue>
#include <set>
#include <vector>
using namespace std;

// ============================================
// 1. FUNCTION-BASED COMPARATORS
// ============================================

// Simple comparator function for ascending order
bool ascending(int a, int b) { return a < b; }

// Comparator for descending order
bool descending(int a, int b) { return a > b; }

// Comparator for custom objects
struct Student {
  string name;
  int marks;
  int age;
};

// Sort by marks (descending)
bool compareByMarks(const Student &a, const Student &b) {
  return a.marks > b.marks;
}

// Sort by name (ascending)
bool compareByName(const Student &a, const Student &b) {
  return a.name < b.name;
}

// Sort by age (ascending), if same then by marks (descending)
bool compareByAgeAndMarks(const Student &a, const Student &b) {
  if (a.age != b.age) {
    return a.age < b.age;
  }
  return a.marks > b.marks;
}

// ============================================
// 2. FUNCTOR (FUNCTION OBJECT) COMPARATORS
// ============================================

struct CompareDescending {
  bool operator()(int a, int b) const { return a > b; }
};

struct CompareStudentByMarks {
  bool operator()(const Student &a, const Student &b) const {
    return a.marks > b.marks;
  }
};

// ============================================
// 3. LAMBDA COMPARATORS
// ============================================

void demonstrateLambdaComparators() {
  vector<int> nums = {5, 2, 8, 1, 9};

  // Lambda for descending order
  sort(nums.begin(), nums.end(), [](int a, int b) { return a > b; });

  cout << "Lambda descending: ";
  for (int x : nums)
    cout << x << " ";
  cout << endl;

  // Lambda for sorting by absolute value
  vector<int> nums2 = {-5, 2, -8, 1, -9};
  sort(nums2.begin(), nums2.end(),
       [](int a, int b) { return abs(a) < abs(b); });

  cout << "Sorted by absolute value: ";
  for (int x : nums2)
    cout << x << " ";
  cout << endl;
}

// ============================================
// 4. COMPARATORS WITH PRIORITY QUEUE
// ============================================

void demonstratePriorityQueue() {
  // Max heap (default)
  priority_queue<int> maxHeap;
  maxHeap.push(5);
  maxHeap.push(2);
  maxHeap.push(8);

  cout << "Max heap top: " << maxHeap.top() << endl;

  // Min heap using greater<int>
  priority_queue<int, vector<int>, greater<int>> minHeap;
  minHeap.push(5);
  minHeap.push(2);
  minHeap.push(8);

  cout << "Min heap top: " << minHeap.top() << endl;

  // Custom comparator for priority queue
  auto cmp = [](int a, int b) { return a > b; }; // Min heap
  priority_queue<int, vector<int>, decltype(cmp)> customPQ(cmp);
  customPQ.push(5);
  customPQ.push(2);
  customPQ.push(8);

  cout << "Custom PQ top: " << customPQ.top() << endl;
}

// ============================================
// 5. COMPARATORS WITH SET/MAP
// ============================================

void demonstrateSetWithComparator() {
  // Set with custom comparator (descending order)
  set<int, greater<int>> s;
  s.insert(5);
  s.insert(2);
  s.insert(8);

  cout << "Set with descending order: ";
  for (int x : s)
    cout << x << " ";
  cout << endl;

  // Set with lambda comparator
  auto cmp = [](int a, int b) { return a > b; };
  set<int, decltype(cmp)> s2(cmp);
  s2.insert(5);
  s2.insert(2);
  s2.insert(8);

  cout << "Set with lambda: ";
  for (int x : s2)
    cout << x << " ";
  cout << endl;
}

// ============================================
// 6. PAIR COMPARATORS
// ============================================

void demonstratePairComparators() {
  vector<pair<int, int>> pairs = {{3, 5}, {1, 8}, {3, 2}, {1, 5}};

  // Default: sorts by first, then second (both ascending)
  sort(pairs.begin(), pairs.end());

  cout << "Default pair sort: ";
  for (auto p : pairs)
    cout << "(" << p.first << "," << p.second << ") ";
  cout << endl;

  // Custom: sort by second element descending
  sort(pairs.begin(), pairs.end(),
       [](pair<int, int> a, pair<int, int> b) { return a.second > b.second; });

  cout << "Sort by second (desc): ";
  for (auto p : pairs)
    cout << "(" << p.first << "," << p.second << ") ";
  cout << endl;

  // Sort by first ascending, if same then second descending
  sort(pairs.begin(), pairs.end(), [](pair<int, int> a, pair<int, int> b) {
    if (a.first != b.first)
      return a.first < b.first;
    return a.second > b.second;
  });

  cout << "First asc, second desc: ";
  for (auto p : pairs)
    cout << "(" << p.first << "," << p.second << ") ";
  cout << endl;
}

// ============================================
// 7. STABLE SORT
// ============================================

void demonstrateStableSort() {
  vector<Student> students = {{"Alice", 85, 20},
                              {"Bob", 90, 21},
                              {"Charlie", 85, 19},
                              {"David", 90, 20}};

  // stable_sort maintains relative order of equal elements
  stable_sort(students.begin(), students.end(), compareByMarks);

  cout << "Stable sort by marks:" << endl;
  for (auto &s : students) {
    cout << s.name << " (marks: " << s.marks << ", age: " << s.age << ")"
         << endl;
  }
}

// ============================================
// MAIN FUNCTION - DEMONSTRATIONS
// ============================================

int main() {
  cout << "========== COMPARATORS IN C++ ==========" << endl << endl;

  // 1. Basic sorting with function comparators
  cout << "1. FUNCTION COMPARATORS:" << endl;
  vector<int> nums = {5, 2, 8, 1, 9};

  sort(nums.begin(), nums.end(), ascending);
  cout << "Ascending: ";
  for (int x : nums)
    cout << x << " ";
  cout << endl;

  sort(nums.begin(), nums.end(), descending);
  cout << "Descending: ";
  for (int x : nums)
    cout << x << " ";
  cout << endl << endl;

  // 2. Sorting custom objects
  cout << "2. CUSTOM OBJECT COMPARATORS:" << endl;
  vector<Student> students = {{"Alice", 85, 20},
                              {"Bob", 90, 21},
                              {"Charlie", 75, 19},
                              {"David", 90, 20}};

  sort(students.begin(), students.end(), compareByMarks);
  cout << "Sorted by marks:" << endl;
  for (auto &s : students) {
    cout << s.name << " - " << s.marks << endl;
  }
  cout << endl;

  sort(students.begin(), students.end(), compareByAgeAndMarks);
  cout << "Sorted by age, then marks:" << endl;
  for (auto &s : students) {
    cout << s.name << " (age: " << s.age << ", marks: " << s.marks << ")"
         << endl;
  }
  cout << endl;

  // 3. Functor comparators
  cout << "3. FUNCTOR COMPARATORS:" << endl;
  sort(nums.begin(), nums.end(), CompareDescending());
  cout << "Using functor: ";
  for (int x : nums)
    cout << x << " ";
  cout << endl << endl;

  // 4. Lambda comparators
  cout << "4. LAMBDA COMPARATORS:" << endl;
  demonstrateLambdaComparators();
  cout << endl;

  // 5. Priority queue
  cout << "5. PRIORITY QUEUE COMPARATORS:" << endl;
  demonstratePriorityQueue();
  cout << endl;

  // 6. Set with comparators
  cout << "6. SET COMPARATORS:" << endl;
  demonstrateSetWithComparator();
  cout << endl;

  // 7. Pair comparators
  cout << "7. PAIR COMPARATORS:" << endl;
  demonstratePairComparators();
  cout << endl;

  // 8. Stable sort
  cout << "8. STABLE SORT:" << endl;
  demonstrateStableSort();

  return 0;
}
