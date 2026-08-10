#include<bits/stdc++.h>
using namespace std;
int main()
{
    long long r,b,c,d,e,z;
    cin>>r>>b>>c>>d>>e;
    long long ans1=r*c+b*d;
    long long k=min(r,b);
    long long ans2=k*2*e+(r-k)*c+(b-k)*d;
    long long ans=max(ans1,ans2);
    cout << ans << endl;
    return 0;
}