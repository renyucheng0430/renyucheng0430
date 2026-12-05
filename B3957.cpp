#include<bits/stdc++.h> 
using namespace std;
int a[1005];
int main()
{
    int flag=0;
    int n;
    cin>>n;
    double b;
    for(int i=1;i<=n;i++)
    {
        cin>>a[i];
    }
    for(int i=1;i<=n;i++)
    {
        for(int j=1;j<=n;j++)
        {
            b=sqrt(a[i]*1.00+a[j]*1.00)*1.00;
            if(b==int(b))
            {
                flag++;
                break;
            }
        }
    }
    cout<<flag<<endl;
	return 0; 
}