
#include <iostream>
#include <queue>
#include <vector>

using namespace std;

/**
 * Definition for singly-linked list.
 */
struct ListNode {
  int val;
  ListNode *next;
  ListNode() : val(0), next(nullptr) {}
  ListNode(int x) : val(x), next(nullptr) {}
  ListNode(int x, ListNode *next) : val(x), next(next) {}
};

/**
 * 23. Merge k Sorted Lists
 *
 * ---------------------------------------------------------------------
 * 💡 THINKING PROCESS (Hinglish)
 * ---------------------------------------------------------------------
 *
 * 1.  **Problem Samajhna**:
 *     - Hame `k` sorted linked lists di gayi hain.
 *     - En sabko merge karke ek single sorted linked list banani hai.
 *     - Example:
 *       List 1: 1 -> 4 -> 5
 *       List 2: 1 -> 3 -> 4
 *       List 3: 2 -> 6
 *       Output: 1 -> 1 -> 2 -> 3 -> 4 -> 4 -> 5 -> 6
 *
 * 2.  **Brute Force Approach**:
 *     - Sabhi lists ke elements ko ek vector mein daal do.
 *     - Vector ko sort kar do.
 *     - Sorted vector se nayi linked list bana lo.
 *     - **Complexity**: $O(N \log N)$ where $N$ is total elements across all
 * lists. Space: $O(N)$ for vector.
 *     - Yeh approach simple hai but extra space leta hai aur `N` bada ho sakta
 * hai.
 *
 * 3.  **Better Approach (Compare One by One)**:
 *     - Jaise hum 2 sorted lists ko merge karte hain, vaise hi `k` lists ke
 * heads ko compare karein.
 *     - Har step par `k` lists ke heads mein se minimum value dhundein aur usse
 * result list mein add karein.
 *     - **Time Complexity**: Har element pick karne ke liye `k` comparisons.
 * Total `N` elements. So $O(N \cdot k)$.
 *     - Agar `k` bada hai, toh yeh slow ho jayega.
 *
 * 4.  **Optimal Approach (Min-Heap / Priority Queue)**:
 *     - Hame har baar `k` heads mein se *minimum* chahiye.
 *     - Is kaam ke liye **Min-Heap** sabse best data structure hai.
 *     - **Logic**:
 *       1. Sabhi `k` lists ke head nodes ko min-heap mein daal do.
 *       2. Heap ka top element hamesha smallest hoga.
 *       3. Use pop karo, result list mein add karo.
 *       4. Jis list se node pop kiya, agar uska next node exist karta hai, toh
 * use heap mein push kar do.
 *       5. Repeat jab tak heap empty na ho jaye.
 *     - **Time Complexity**: Heap size maximum `k` hoga. Insertion/Deletion
 * takes $O(\log k)$. Total $N$ elements process honge. So, $O(N \log k)$.
 *     - **Space Complexity**: Heap mein max `k` elements rahenge at a time. So,
 * $O(k)$.
 *
 * 5.  **Edge Cases**:
 *     - `lists` vector empty ho sakti hai.
 *     - Koi specific list empty ho sakti hai (NULL).
 *     - Sirf ek hi list ho sakti hai.
 *
 * ---------------------------------------------------------------------
 * 🧩 DRY RUN
 * ---------------------------------------------------------------------
 * Input: lists = [[1,4,5], [1,3,4], [2,6]]
 *
 * 1.  **Initialization**:
 *     - Min-Heap `pq`. Custom comparator chahiye jo nodes ki values compare
 * kare.
 *     - `dummy` node (-1), `tail` points to `dummy`.
 *
 * 2.  **Push Heads**:
 *     - Push 1 (List 1), 1 (List 2), 2 (List 3).
 *     - Heap: [1 (L1), 1 (L2), 2 (L3)] (Order may vary internally, but top is
 * 1).
 *
 * 3.  **Iteration 1**:
 *     - Pop min: 1 (say from L1).
 *     - Result: 1
 *     - Next of L1 is 4. Push 4.
 *     - Heap: [1 (L2), 2 (L3), 4 (L1)]
 *
 * 4.  **Iteration 2**:
 *     - Pop min: 1 (from L2).
 *     - Result: 1 -> 1
 *     - Next of L2 is 3. Push 3.
 *     - Heap: [2 (L3), 4 (L1), 3 (L2)] -> reordered -> [2, 3, 4]
 *
 * 5.  **Iteration 3**:
 *     - Pop min: 2 (from L3).
 *     - Result: 1 -> 1 -> 2
 *     - Next of L3 is 6. Push 6.
 *     - Heap: [3, 4, 6]
 *
 * ... and so on until heap is empty.
 */

// Comparator strict weak ordering for priority_queue
struct CompareNodes {
  bool operator()(ListNode *a, ListNode *b) {
    // Min-heap chahiye, isliye agar a > b hai toh a neeche jayega (swapped)
    return a->val > b->val;
  }
};

class Solution {
public:
  ListNode *mergeKLists(vector<ListNode *> &lists) {
    // Min-heap to store the current head of each list
    priority_queue<ListNode *, vector<ListNode *>, CompareNodes> pq;

    // Step 1: Push initial heads of all non-empty lists
    for (ListNode *list : lists) {
      if (list != nullptr) {
        pq.push(list);
      }
    }

    // Dummy head to simplify result list construction
    ListNode *dummy = new ListNode(-1);
    ListNode *tail = dummy;

    // Step 2: Process the heap
    while (!pq.empty()) {
      // Get the smallest node
      ListNode *minNode = pq.top();
      pq.pop();

      // Add to result list
      tail->next = minNode;
      tail = tail->next;

      // Push the next node from the same list if it exists
      if (minNode->next != nullptr) {
        pq.push(minNode->next);
      }
    }

    return dummy->next;
  }
};

// ---------------------------------------------------------------------
// 🧪 Test Function
// ---------------------------------------------------------------------
void printList(ListNode *head) {
  while (head) {
    cout << head->val << " -> ";
    head = head->next;
  }
  cout << "NULL" << endl;
}

int main() {
  // Creating sample lists
  // List 1: 1 -> 4 -> 5
  ListNode *l1 = new ListNode(1);
  l1->next = new ListNode(4);
  l1->next->next = new ListNode(5);

  // List 2: 1 -> 3 -> 4
  ListNode *l2 = new ListNode(1);
  l2->next = new ListNode(3);
  l2->next->next = new ListNode(4);

  // List 3: 2 -> 6
  ListNode *l3 = new ListNode(2);
  l3->next = new ListNode(6);

  vector<ListNode *> lists = {l1, l2, l3};

  cout << "Input Lists:" << endl;
  printList(l1);
  printList(l2);
  printList(l3);

  Solution sol;
  ListNode *result = sol.mergeKLists(lists);

  cout << "\nMerged List:" << endl;
  printList(result);

  return 0;
}
