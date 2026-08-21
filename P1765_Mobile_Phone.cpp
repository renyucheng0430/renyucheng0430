#include<bits/stdc++.h> 
using namespace std;
int main()
{
    string arr;
    int a=0;
    getline(cin,arr);
    for (int i=0;i<arr.length();i++)
    {
        if (arr[i]=='a' || arr[i]=='d' || arr[i]=='j' || arr[i]=='g' || arr[i]=='m' || arr[i]=='p' || arr[i]=='t' || arr[i]=='w' || arr[i]==' ')
        {
            a++;
        }
        else if (arr[i]=='b' || arr[i]=='e' || arr[i]=='k' || arr[i]=='h' || arr[i]=='n' || arr[i]=='q' || arr[i]=='u' || arr[i]=='x')
        {
            a+=2;
        }
        else if (arr[i]=='c' || arr[i]=='f' || arr[i]=='l' || arr[i]=='i' || arr[i]=='o' || arr[i]=='r' || arr[i]=='v' || arr[i]=='y')
        {
            a+=3;
        }
        else if (arr[i]=='s' || arr[i]=='z')
        {
            a+=4;
        }
    }
    cout<<a;
	return 0; 
}