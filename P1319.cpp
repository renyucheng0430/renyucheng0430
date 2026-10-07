#include<bits/stdc++.h> 
using namespace std;
int main()
{
    int n,count1=0,b=0;
    cin>>n;
    int grid[n][n];
    for(int i=0;i<n;i++)
    {
        for(int j=0;j<n;j++)
        {
            cin>>grid[i][j];
        }
    }
    for (int i=0;i<n;i++)
    {
        for (int j=0;j<n;j++)
        {
            if (grid[i][j]==1)
            {
                count1++;
                cout<<b<<' ';
                b=0;
            }
            else if (grid[i][j]==0)
            {
                b++;
                cout<<count1<<' ';
                count1=0;
            }
        }
    }
	return 0; 
}