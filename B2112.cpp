#include<bits/stdc++.h> 
using namespace std;
int pd[1000];
int main()
{
    int n;
    string player1, player2;
    cin >> n;
    for (int i=0;i<n;i++)
    {
        cin>>player1>>player2;
        if (player1=="Rock")
        {
            if (player2=="Rock")
            {
                pd[i]=0;
            }
            else if (player2=="Paper")
            {
                pd[i]=2;
            }
            else
            {
                pd[i]=1;
            }
        }
        else if (player1=="Paper")
        {
            if (player2=="Rock")
            {
                pd[i]=1;
            }
            else if (player2=="Paper")
            {
                pd[i]=0;
            }
            else
            {
                pd[i]=2;
            }
        }
        else
        {
            if (player2=="Rock")
            {
                pd[i]=2;
            }
            else if (player2=="Paper")
            {
                pd[i]=1;
            }
            else
            {
                pd[i]=0;
            }
        }
        
    }
    for (int i=0;i<n;i++)
    {
        if (pd[i]==0)
        {
            cout<<"Tie"<<endl;
        }
        else if (pd[i]==1)
        {
            cout<<"Player1"<<endl;
        }
        else
        {
            cout<<"Player2"<<endl;
        }
    }
	return 0; 
}