#include<bits/stdc++.h> 
using namespace std;
char arr[8]={};
int main()
{
    cin>>arr;
	int count=0;
	for(char i:arr)
	{
		if (i=='1')
		{
			count++;
		}
	}
	cout<<count;
	return 0; 
}