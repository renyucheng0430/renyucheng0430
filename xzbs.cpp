#include<bits/stdc++.h> 
using namespace std;
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n,t;
    cin>>t;
    while(t--)
    {
        cin>>n;
        vector<int> a(n);
        for(int i=0;i<n;i++)
            cin>>a[i];
        int mx=*max_element(a.begin(),a.end());
        bool ok=true;
        for(int x:a)
            if(mx%x!=0)
            {
                ok=false;
                break;
            }
        cout<<(ok?"Yes":"No")<<"\n";
    }
	return 0; 
}