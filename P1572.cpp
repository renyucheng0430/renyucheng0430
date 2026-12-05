//d:\桌面文件\renyucheng0430\P1572.cpp
#include<bits/stdc++.h>
using namespace std;
int main()
{
    string s;
    cin >> s;
    long long rn = 0, rd = 1;
    size_t i = 0;
    while (i < s.size()) {
        int sign = 1;
        if (s[i] == '-') { sign = -1; i++; }
        else if (s[i] == '+') i++;

        long long n = 0;
        while (isdigit(s[i])) n = n * 10 + (s[i++] - '0');
        i++;
        long long d = 0;
        while (i < s.size() && isdigit(s[i])) d = d * 10 + (s[i++] - '0');

        n *= sign;
        rn = rn * d + n * rd;
        rd = rd * d;
        long long g = __gcd(abs(rn), rd);
        rn /= g; rd /= g;
    }
    if (rd == 1) cout << rn << endl;
    else cout << rn << '/' << rd << endl;
    return 0;
}