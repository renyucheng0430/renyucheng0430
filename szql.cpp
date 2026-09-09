#include<bits/stdc++.h> 
using namespace std;
int arr[100];
int arrmax()
{
    int max = arr[0];
    int a;
    for (int i = 1; i < 100; i++)
    {
        if (arr[i] > max)
        {
            max = arr[i];
            a=i;
        }
    }
    return a;
}
int arrmin()
{
    int min = arr[0];
    for (int i = 1; i < 100; i++)
    {
        if (arr[i] < min && arr[i] != 0)
        {
            min = arr[i];
        }
    }
    return min;
}
int main()
{
    int n,a;
    cin >> n;
    for (int i=0;i<n;i++)
    {
        cin >> arr[i];
    }
    while (arrmax() != arrmin())
    {
       arr[arrmax()]-=arrmin();
       a++;
    }
    cout << a << endl;
	return 0; 
}