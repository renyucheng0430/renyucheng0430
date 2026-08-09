#include<bits/stdc++.h> 
using namespace std;
int main()
{
    int n;
    cin>>n;
    vector<bool> lights;
    for (long long i = 0; i < n; i++)
    {
        lights.push_back(false);
    }
    for (long long i = 1; i <= n; i++)
    {
        for (size_t j = 1; j <= n; j++)
        {
            if (j%i==0)
            {
                lights[j-1]=!lights[j-1];
            }
        }
        
    }
    for (size_t i = 0; i < n; i++)
    {
        if (lights[i])
        {
            cout<<i+1<<' ';
        }
        
    }
    
	return 0; 
}