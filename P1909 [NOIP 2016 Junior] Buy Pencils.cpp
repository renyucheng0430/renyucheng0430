#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n,s1,s2,s3,s4,s5,s6,j1=0,j2=0,j3=0,p1=0,p2=0,p3=0,z1=0,z2=0,z3=0;
    cin >> n >> s1 >> s2 >> s3 >> s4 >> s5 >> s6;
    for (size_t i = 0;; i++)
    {
        if (p1>=n)
        {
            if (j3>=j1)
            {
                if (j2>=j1)
                {
                    z1=p1;
                }
            }
        }
        else if(p2>=n)
        {
            if (j3>=j2)
            {
                if (j1>=j2)
                {
                    z2=p2;
                }
            }
        }
        else if(p3>=n)
        {
            if (j1>=j3)
            {
                if (j2>=j3)
                {
                    z3=p3;
                }
            }
        }if (z1==0)
        {
            p1+=s2;
            j1+=s1;
        }
        else if(z2==0)
        {
            p2+=s4;
            j2+=s3;
        }
        else if(z3==0)
        {
            p3+=s6;
            j3+=s5;
        }
        if (z1!=0&&z2!=0&&z3!=0)
        {
            break;
        }
    }
    cout<<max(z1,max(z2,z3))<<endl;
	return 0; 
}