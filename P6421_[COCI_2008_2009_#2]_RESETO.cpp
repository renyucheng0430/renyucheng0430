#include<bits/stdc++.h> 
using namespace std;
bool arr[1000];
int main()
{
    int n,k,f=0;
    cin >> n >> k;
    for (size_t i = 2; i <= n; i++)
    {
        if (!arr[i-2])
        {
            arr[i-2] = true;
            f++;
            if(f == k){
                cout << i;
                return 0;
            }
            for (size_t j = 2*i; j <= n; j+=i)
            {
                if (j%i==0)
                {
                    if (arr[j-2] == false)
                    {
                        arr[j-2] = true;
                        f++;
                    }
                    if (f == k)
                    {
                        cout << j;
                        return 0;
                    }
                }
            }
        }
    }
	return 0; 
}