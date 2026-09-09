#include<bits/stdc++.h> 
using namespace std;
int main()
{
    int m,n,z=0;
    cin>>m>>n;
    vector<int> v(m+1, 0);
    int p,k;
    for (int i=0;i<n;i++)
    {
        cin>>p>>k;
        if (k<v[p] || v[p]==0)
        {
            v[p]=k;
        }
    }
    for (int i=0;i<m;i++)
    {
        z+=v[i+1];
    }
    cout<<z<<endl;
	return 0; 
}