#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    if(!(cin>>n)) return 0;
    vector<long long>a(n);
    for(int i=0;i<n;i++) cin>>a[i];
    if(n==0){
        cout<<0;
        return 0;
    }
    int best=1, cur=1;
    for(int i=1;i<n;i++){
        if(a[i]==a[i-1]+1) cur++;
        else cur=1;
        if(cur>best) best=cur;
    }
    cout<<best;
    return 0;
}
