#include<bits/stdc++.h> 
using namespace std;

int main() {
    int n;
    cin >> n;
    long long sum = 0;
    long long b = 0;
    for (int i = 0; i < n; ++i) {
        long long a;
        cin >> a;
        long long cur;
        if (i == 0) {
            cur = a;
        } else {
            cur = max(a, b + 1);
        }
        sum += cur;
        b = cur;
    }
    cout << sum << endl;
    return 0;
}