#include<bits/stdc++.h> 
using namespace std;
int main()
{
    int a,b,c,d,p,m,g,e=0,f=0;
    bool g1,g2;
    cin>>a>>b>>c>>d>>p>>m>>g;
    for (int i=0;i<max(max(p,m),g);i++)
    {
        if (e==a)
        {
            e=0;
            g1=false;
        }
        if (e==b)
        {
            e=0;
            g1=true;
        }
        if (f==c)
        {
            f=0;
            g2=false;
        }
        if (f==d)
        {
            f=0;
            g2=true;
        }
        if (i==p||i==m||i==g)
        {
            if (g1==true&&g2==true)
            {
                cout<<"both"<<endl;
            }
            else if (g1==true || g2==true)
            {
                cout<<"one"<<endl;
            }
            else
            {
                cout<<"none"<<endl;
            }
        }
        e++;
        f++;
    }
	return 0; 
}