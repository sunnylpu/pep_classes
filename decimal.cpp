#include <iostream>
using namespace std;

int decimalToBinary(int n) {
    int ans = 0;
    int power = 1;
    while (n > 0) {
        int bit = n % 2;
        ans += bit * power;
        power *= 10;
        n /= 2;
    }
    return ans;
}

int binaryToDecimal(int n) {
    int ans = 0;
    int base = 1;
    while (n > 0) {
        int last_digit = n % 10;
        ans += last_digit * base;
        base *= 2;
        n /= 10;
    }
    return ans;
}

int main() {
    int n;
    cout << "Enter a decimal number: ";
    cin >> n;

    int binary = decimalToBinary(n);
    cout << "Decimal to Binary: " << binary << endl;

    int decimal = binaryToDecimal(binary);
    cout << "Binary to Decimal: " << decimal << endl;

    return 0;
}
