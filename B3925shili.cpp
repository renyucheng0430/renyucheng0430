#include<bits/stdc++.h>
using namespace std;

int main()
{
    int N, i;
    cin >> N >> i;
    // 从最后一轮开始试探
    long long y = 1;
    while(true)
    {
        long long now = y;
        bool ok = true;
        // 往前倒推 N 次
        for(int step = 1; step <= N; step++)
        {
            // now 是下一轮剩下的，求上一轮的x
            if(now * N % (N-1) != 0)
            {
                ok = false;
                break;
            }
            now = now * N / (N-1) + i;
        }
        if(ok)
        {
            cout << now << endl;
            break;
        }
        y++;
    }
    return 0;
}