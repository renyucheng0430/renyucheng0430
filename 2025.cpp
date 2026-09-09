#include<bits/stdc++.h> 
using namespace std;
int main()
{
	int x,y;
	cin>>x;
	int i=0;
	while (1)
	{
		if ((x&i)+(x|i)==2025)
		{
			y=i;
			cout<<y;
			break;
		}
		else if((x&i)+(x|i)>2025)
		{
			cout<<"-1";
			break;
		}
		i++;
	}
	return 0; 
}