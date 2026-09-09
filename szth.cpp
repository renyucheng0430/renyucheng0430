#include<bits/stdc++.h> 
using namespace std;
int a[100003];
int amax(long long n)
{
    int max = a[0];
    for(long long i=1;i<n;i++)
    {
        if(a[i]>max)
        {
            max = a[i];
        }
    }
    return max;
}
int amin(long long n)
{
    int min = a[0];
    for(long long i=1;i<n;i++)
    {
        if(a[i]<min)
        {
            min = a[i];
        }
    }
    return min;
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long n,k;
    cin>>n>>k;
    for(size_t i=0;i<n;i++)
    {
        cin>>a[i];
    }
    long long max = amax(n);
    long long min = amin(n);
    for (size_t i=0;i<n;i++)
    {
        if (a[i]<k)
        {
            a[i]=min;
        }
        else if (a[i]>k)
        {
            a[i]=max;
        }
    }
    for (size_t i=0;i<n;i++)
    {
        cout<<a[i]<<" ";
    }
	return 0; 
}