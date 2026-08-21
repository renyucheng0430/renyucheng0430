#include<bits/stdc++.h> 
using namespace std;
int arr[10];
int main()
{
    vector<int> v;
    vector<int> vv;
    int n,a;
    cin>>n;
    for (int i=0;i<n;i++)
    {
        cin>>a;
        v.push_back(a);
    }
    for (int i=0;i<10;i++)
    {
        cin>>arr[i];
    }
    for (int i=0;i<n;i++)
    {
        vv.push_back(arr[v[i]]);
    }
    for (int i=0;i<n;i++)
    {
        cout<<vv[i]<<' ';
    }
	return 0; 
}