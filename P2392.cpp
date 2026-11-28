#include<bits/stdc++.h>
using namespace std;
int L,R,minn,ans;
int s[5];
int a[21][5];
void f(int x,int y){
	if(x>s[y]){
		minn=min(minn,max(L,R));
		return;
	}
	L+=a[x][y];
	f(x+1,y);
	L-=a[x][y];
	R+=a[x][y];
	f(x+1,y);
	R-=a[x][y];
}
int main(){
	cin>>s[1]>>s[2]>>s[3]>>s[4];
	for(int i=1;i<=4;i++){
		L=R=0;
		minn=100868611;
		for(int j=1;j<=s[i];j++)
			cin>>a[j][i];
		f(1,i);
		ans+=minn;
	}
	cout<<ans;
	return 0;
}
