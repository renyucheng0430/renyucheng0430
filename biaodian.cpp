#include<bits/stdc++.h> 
using namespace std;
void swap(int* x,int* y )
{

int *temp=x;
x=y;
y=temp;

}

void swap(int x, int y )
{
int temp=x;
x=y;
y=temp;

}

void swap(int* x,int* y)
{
int temp =* x;
*x =* y;
*y=temp;
}
int main()
{
	return 0; 
}