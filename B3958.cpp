//d:\桌面文件\renyucheng0430\B3958.cpp
#include<bits/stdc++.h>
using namespace std;

bool checkDelete(const string& longer, const string& shorter)
{
    int k = 0;
    while (k < (int)shorter.size() && longer[k] == shorter[k]) k++;
    return longer.substr(0, k) + longer.substr(k + 1) == shorter;
}

bool similar(const string& a, const string& b)
{
    if (a.size() == b.size()) {
        int diff = 0;
        for (int i = 0; i < (int)a.size(); i++)
            if (a[i] != b[i]) diff++;
        return diff <= 1;
    }
    if (a.size() == b.size() + 1) return checkDelete(a, b);
    if (b.size() == a.size() + 1) return checkDelete(b, a);
    return false;
}

int main()
{
    int t;
    cin >> t;
    while (t--) {
        string a, b;
        cin >> a >> b;
        cout << (similar(a, b) ? "similar" : "not similar") << endl;
    }
    return 0;
}
