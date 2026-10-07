#include<bits/stdc++.h> 
using namespace std;
int main()
{
    int n;
    cin>>n;
    vector<bool> isPrime(n + 1, true);
    if (n >= 0) isPrime[0] = false;
    if (n >= 1) isPrime[1] = false;

    for (int i = 2; i * i <= n; ++i) {
        if (isPrime[i]) {
            for (int j = i * i; j <= n; j += i) {
                isPrime[j] = false;
            }
        }
    }

    for (int i = 2; i + 2 <= n; ++i) {
        if (isPrime[i] && isPrime[i + 2]) {
            cout << i << " " << i + 2 << endl;
        }
    }
	return 0; 
}