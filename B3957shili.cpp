#include<bits/stdc++.h>
using namespace std;
int main()
{
int n;
    cin >>n;
    vector<int>a(n);
    for(int i=0; i<n; i++){
        cin >>a[i];
    }
    int ans =0;//i<j
    for(int i=0;i<n; i++){
        for(int j=i+1;j<n; j++){
            int s=a[i]+a[j];
            int k =sqrt(s);
            if(k*k ==s){ans++;}
        }
    }
    cout<<ans<<endl;
    return 0;
}
