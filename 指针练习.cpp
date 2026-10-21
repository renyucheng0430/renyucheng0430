#include<bits/stdc++.h> 
using namespace std;
void swap(int &x,int &y)
{
    int c=x;
    x=y;
    y=c;
}
int main()
{
    int x=3,y=7;
    swap(x,y);
    cout<<x<<' '<<y;
	return 0; 
}