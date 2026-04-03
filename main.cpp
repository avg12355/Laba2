#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

struct BigInt {
    std::vector<int> d;

    BigInt(long long n = 0) {
        if (n == 0) d.push_back(0);
        while (n > 0) {
            d.push_back(n % 10);
            n /= 10;
        }
    }

    void print() const {
        for (int i = static_cast<int>(d.size()) - 1; i >= 0; i--) std::cout << d[i];
        std::cout << std::endl;
    }

    void multiply(int x) {
        int carry = 0;
        for (size_t i = 0; i < d.size() || carry; i++) {
            if (i == d.size()) d.push_back(0);
            long long cur = carry + d[i] * 1LL * x;
            d[i] = static_cast<int>(cur % 10);
            carry = static_cast<int>(cur / 10);
        }
        while (d.size() > 1 && d.back() == 0) d.pop_back();
    }

    BigInt operator+(const BigInt& other) const {
        BigInt res; 
        res.d.clear();
        int carry = 0;
        for (size_t i = 0; i < std::max(d.size(), other.d.size()) || carry; i++) {
            int sum = carry + (i < d.size() ? d[i] : 0) + (i < other.d.size() ? other.d[i] : 0);
            res.d.push_back(sum % 10);
            carry = sum / 10;
        }
        return res;
    }

    BigInt operator-(const BigInt& other) const {
        BigInt res = *this;
        int borrow = 0;
        for (size_t i = 0; i < other.d.size() || borrow; i++) {
            int sub = (i < other.d.size() ? other.d[i] : 0) + borrow;
            if (res.d[i] < sub) {
                res.d[i] = res.d[i] + 10 - sub;
                borrow = 1;
            } else {
                res.d[i] -= sub;
                borrow = 0;
            }
        }
        while (res.d.size() > 1 && res.d.back() == 0) res.d.pop_back();
        return res;
    }
};

BigInt power2(int n) {
    BigInt res(1);
    for (int i = 0; i < n; i++) res.multiply(2);
    return res;
}

int main() {
    int n1; 
    std::cout << "1. Enter n for n! (n > 100): "; 
    std::cin >> n1;
    BigInt fact(1);
    for (int i = 2; i <= n1; i++) fact.multiply(i);
    std::cout << "Result: "; 
    fact.print();

    int n2; 
    std::cout << "2. Enter n for 2^n (n > 64): "; 
    std::cin >> n2;
    std::cout << "Result: "; 
    power2(n2).print();

    int a3, b3; 
    std::cout << "3. Enter n and m for 2^n + 2^m: "; 
    std::cin >> a3 >> b3;
    std::cout << "Result: "; 
    (power2(a3) + power2(b3)).print();

    int a4, b4; 
    std::cout << "4. Enter n and m (n > m) for 2^n - 2^m: "; 
    std::cin >> a4 >> b4;
    std::cout << "Result: "; 
    (power2(a4) - power2(b4)).print();

    int n5; 
    std::cout << "5. Enter n for Fibonacci (n > 100): "; 
    std::cin >> n5;
    BigInt f1(0), f2(1);
    for (int i = 2; i <= n5; i++) {
        BigInt next = f1 + f2;
        f1 = f2;
        f2 = next;
    }
    std::cout << "Result: "; 
    (n5 == 0 ? f1 : f2).print();

    return 0;
}