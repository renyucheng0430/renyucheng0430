#include <iostream>
using namespace std;
typedef long long ll;

int main() {
    int N, i;
    cin >> N >> i;
    if (N == 1) {
        cout << 1 << endl;
        return 0;
    }
    int step = N - 1;
    // s 是最后一轮分配前的鱼数，必须是 step 的倍数
    for (ll s = step; ; s += step) {
        ll now = s;
        bool ok = true;
        for (int t = 1; t <= N; t++) {
            if ((now * N) % step != 0) {
                ok = false;
                break;
            }
            now = now * N / step + i;
        }
        if (ok) {
            cout << now << endl;
            break;
        }
    }
    return 0;
}