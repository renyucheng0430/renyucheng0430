//d:\桌面文件\renyucheng0430\B3842.cpp
#include<bits/stdc++.h>
using namespace std;
bool a[1005];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < m; i++) {
        int x;
        cin >> x;
        a[x] = 1;
    }

    // 判断是否全部到达
    bool allHere = true;
    for (int i = 0; i < n; i++)
        if (a[i] == 0) { allHere = false; break; }

    if (allHere) {
        cout << n << endl;
    } else {
        bool first = true;
        // 输出未到达的点
        for (int i = 0; i < n; i++)
            if (a[i] == 0) {
                if (!first) cout << ' ';
                cout << i;
                first = false;
            }
        cout << endl;
    }
    return 0;
}