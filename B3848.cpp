#include<bits/stdc++.h> 
using namespace std;
int srr[105];
int n;
int main()
{
    cin>>n;
    int ans=0;
    for (int i = 0; i<n; i++)
    {
        cin>>srr[i];
    }
    int x;
    cin>>x;
    for (int i = 0; i<n; i++)
    {
        if (x>=srr[i])
        {
            x-=srr[i];
            ans++;
        }
        else
        {
            continue;
        }
    }
    cout<<ans<<endl;
	return 0; 
}