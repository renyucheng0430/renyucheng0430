#include<bits/stdc++.h> 
using namespace std;
int main()
{
    int a,b,c,d,p,m,g,g1j=0,g2j=0;
    cin>>a>>b>>c>>d>>p>>m>>g;
    bool g1=true,g2=true,pp=false,mm=false,gg=false;
    for (int i=1;;i++)
    {
        if (g1j==a && g1)
        {
            g1=false;
            g1j=0;
        }
        if (g2j==c && g2)
        {
            g2=false;
            g2j=0;
        }
        if (g1j==b && !g1)
        {
            g1=true;
            g1j=0;
        }
        if (g2j==d && !g2)
        {
            g2=true;
            g2j=0;
        }
        if (i==p)
        {
            if (g1 && g2)
            {
                cout<<"both"<<endl;
                pp=true;
            }
            else if (!g1 && !g2)
            {
                cout<<"none"<<endl;
                pp=true;
            }
            else
            {
                cout<<"one"<<endl;
                pp=true;
            }
        }
        if (i==m)
        {
            if (g1 && g2)
            {
                cout<<"both"<<endl;
                mm=true;
            }
            else if (!g1 && !g2)
            {
                cout<<"none"<<endl;
                mm=true;
            }
            else
            {
                cout<<"one"<<endl;
                mm=true;
            }
        }
        if (i==g)
        {
            if (g1 && g2)
            {
                cout<<"both"<<endl;
                gg=true;
            }
            else if (!g1 && !g2)
            {
                cout<<"none"<<endl;
                gg=true;
            }
            else
            {
                cout<<"one"<<endl;
                gg=true;
            }
        }
        if (pp && mm && gg)
            break;
        g1j++;
        g2j++;
    }
	return 0; 
}