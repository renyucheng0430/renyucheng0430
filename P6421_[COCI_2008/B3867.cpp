#include<bits/stdc++.h> 
using namespace std;
int  arr[1000];
int main()
{
    int n,d,s;
    cin>>n>>d;
    for (int i = 1; i <= d; i++)
    {
        cin>>arr[s];
        arr[s]+=i;
    }
    for (int i = 0; i < n; i++)
    {
        cout<<arr[i]<<' ';
    }
    
	return 0; 
}