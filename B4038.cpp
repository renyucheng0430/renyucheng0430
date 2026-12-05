#include<bits/stdc++.h>
using namespace std;
int a[10005];
int main()
{
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        long long total = 0;
        for (int i = 0; i < n; i++) {
            cin >> a[i];
            total += a[i];
        }
        long long pre = 0;
        bool ok = false;
        for (int i = 0; i < n - 1; i++) {   
            pre += a[i];
            if (pre * 2 == total) { ok = true; break; }
        }
        cout << (ok ? "Yes" : "No") << endl;
    }
    return 0;
}