#include<bits/stdc++.h> 
using namespace std;
struct investigate
{
    string s;
    int y;
    int m;
    int d;
};
investigate arr[105];
int main()
{
    int n;
    cin>>n;
    for (int i=0;i<n;i++)
    {
        cin>>arr[i].s>>arr[i].y>>arr[i].m>>arr[i].d;
    }
    
    sort(arr,arr+n,[](investigate a,investigate b)
    {
        if (a.y!=b.y)
        {
            return a.y>b.y;
        }
        if (a.m!=b.m)
        {
            return a.m>b.m;
        }
        if (a.d!=b.d)
        {
            return a.d>b.d;
        }
        return a.s<b.s;
    });
    for (int i=n-1;i>=0;i--)
    {
        cout<<arr[i].s<<endl;
    }
	return 0; 
}