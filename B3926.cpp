#include<bits/stdc++.h>
using namespace std;
int rate(const string& u)
{
    if (u == "km" || u == "kg") return 1000000;
    if (u == "m"  || u == "g")  return 1000;
    return 1;                   
}
int main()
{
    int n;
    cin >> n;
    while (n--) {
        int x;
        string u1, eq, q, u2;
        cin >> x >> u1 >> eq >> q >> u2;
        long long ans = (long long)x * rate(u1) / rate(u2);
        cout << x << ' ' << u1 << ' ' << eq << ' ' << ans << ' ' << u2 << endl;
    }
    return 0;
}