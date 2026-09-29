#include<bits/stdc++.h> 
using namespace std;
int arr[1009]={};
int main()
{
    int n,d;
    cin>>n>>d;
    int a=0;
    for (int i=0;i<d;i++)
    {
        cin>>a;
        arr[a]+=i+1;
    }
    for (int i=0;i<n;i++)
    {
        cout<<arr[i]<<' ';
    }
	return 0; 
}