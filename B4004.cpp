#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--)
    {
        int n;
        cin >> n;

        vector<int> values(n);
        for (int &x : values)
        {
            cin >> x;
        }

        bool found = true;
        for (int i = 0; i < n && found; ++i)
        {
            for (int j = 0; j < n; ++j)
            {
                if (values[i] % values[j] != 0)
                {
                    found = false;
                    break;
                }
            }
        }

        cout << (found ? "Yes" : "No") << '\n';
    }
    return 0;
}