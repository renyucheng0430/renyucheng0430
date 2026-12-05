#include <bits/stdc++.h>
using namespace std;

int main()
{
    int n;
    cin >> n;

    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;

        bool possible[4] = {true, true, true, true};
        int base[4] = {2, 8, 10, 16};

        for (char c : s) {
            int value;
            if (c >= '0' && c <= '9') {
                value = c - '0';
            } else {
                value = c - 'A' + 10;
            }

            for (int j = 0; j < 4; j++) {
                if (value >= base[j]) {
                    possible[j] = false;
                }
            }
        }

        cout << possible[0] << ' '<< possible[1] << ' '<< possible[2] << ' '<< possible[3] << '\n';
    }

    return 0;
}