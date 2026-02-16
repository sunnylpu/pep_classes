#include <iostream>
#include <vector>
using namespace std;

bool check(int mid, vector<int>& arr, int target) {
    // Predicate: true when arr[mid] >= target
    return arr[mid] >= target;
}

int main() {
    vector<int> arr = {1, 3, 5, 7, 9};
    int n = arr.size();
    int target = 6;

    int low = 0, high = n;   // IMPORTANT: high = n (imaginary index)

    while (low < high) {
        int mid = low + (high - low) / 2;

        if (check(mid, arr, target))
            high = mid;
        else
            low = mid + 1;
    }

    // After loop, low == high
    if (low < n)
        cout << "First index with value >= " << target << " is " << low << endl;
    else
        cout << "No such index exists" << endl;

    return 0;
}