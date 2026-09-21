#include<bits/stdc++.h>
using namespace std;
int arr[1009];
bool is (int x)
{
	int k=sqrt(x);
	if(k*k==x){
		return true;
	}else{
		return false;
	}
}
int main()
{
	ios::sync_with_stdio(false);
	int n,ans=0;
	cin>>n;
	for(int i=0;i<n;i++){
		cin>>arr[i];
	}
	for(int i=0;i<n;i++){
		for(int j=i+1;j<n;j++){
			if(is(i+j)){
				ans++;
			}
		}
	}
	cout<<ans;
	return 0; 
}
