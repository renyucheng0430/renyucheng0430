#include<bits/stdc++.h> 
using namespace std;
long long arr[100005];
int n;
int main()
{
    cin>>n;
    int k;
    cin>>k;
    for(int i=1;i<=n;i++)
    {
        cin>>arr[i];
    }
    long long Min=LONG_MAX,Max=LONG_MIN;
    for(int i=1;i<=n;i++)
    {
        Min=min(Min,arr[i]);
        Max = max(Max, arr[i]);
    }
    for (int i=0;i<n;i++)
    {
        if (arr[i]<k)
        {
            arr[i]=Min;
        }
        else if (arr[i]>k)
        {
            arr[i]=Max;
        }
    }
    for (int i=0;i<n;i++)
    {
        cout<<arr[i]<<" ";
    }
	return 0; 
}