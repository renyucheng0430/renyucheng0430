#include<bits/stdc++.h> 
using namespace std;
int main()
{
    int m;
    double z;
    for (int i=1;i<=2025;i++)
    {
        m=i*(i+1);
        m=m/2;
        z+=1.00000*1/m;
    }
    printf("%.4lf",z);
	return 0; 
}