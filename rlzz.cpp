#include<bits/stdc++.h> 
using namespace std;
int arr[12]={31,28,31,30,31,30,31,31,30,31,30,31};
int main()
{
    int m,a=0;
    cin>>m;
    cout<<"MON TUE WED THU FRI SAT SUN\n";
    switch (m)
    {
    case 1:
        cout<<"       ";
        a=3;
        break;
    case 2:
        cout<<"                   ";
        a=6;
        break;
    case 3:
        cout<<"                   ";
        a=6;
        break;
    case 4:
        cout<<"   ";
        a=2;
        break;
    case 5:
        cout<<"           ";
        a=4;
        break;
    case 6:
        cout<<"                       ";
        a=7;
        break;
    case 7:
        cout<<"   ";
        a=2;
        break;
    case 8:
        cout<<"               ";
        a=5;
        break;
    case 9:
        a=1;
        break;
    case 10:
        cout<<"       ";
        a=3;
        break;

    case 11:
        cout<<"                   ";
        a=6;
        break;
    case 12:
        a=1;
        break;
    }
    for(int i=1;i<=arr[m-1];i++)
    {
        if(a%7==1)
        {
            cout<<setw(3)<<i;
        }
        else
        {
            cout<<setw(4)<<i;
        }
        if(a%7==0)
        {
            cout<<endl;
        }
        a++;
    }
	return 0; 
}