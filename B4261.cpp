#include<bits/stdc++.h> 
using namespace std;
int main()
{
    int x;
    cin>>x;
    for (int i = 0; i<=2026; i++)
    {
        if ((x&i)+(x|i)==2025)
        {
            cout<<i<<endl;
            break;
        }
    }
    
	return 0; 
}