#include<bits/stdc++.h> 
using namespace std;
int a[100000],b[100000],c[100000];
int main()
{
    int n;
    cin>>n;
    for(int i=0;i<n;i++)
    {
        cin>>a[i];
    }
    for (size_t i = 0; i < n; i++)
    {
        cin>>b[i];
    }
    for (int i=0;i<n;i++)
    {
        c[i]=b[a[i]-1];
    }
    for (size_t i = 0; i < n; i++)
    {
        cout<<c[i]<<' ';
    }
    
	return 0; 
}