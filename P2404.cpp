#include <bits/stdc++.h>
using namespace std;
#define elif else if
using i64 = long long;
int N,a[100005];
void dfs(int n,int step,int last);
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>N;
    dfs(N,0,1);
    return 0;
}
void dfs(int n,int step,int last){
    if(n==0){
        if(step<2)return;
        for(int i=1;i<step;i++){
            cout<<a[i]<<'+';
        }
        cout<<a[step]<<endl;
    }
    else{
        for(int i=last;i<=n;i++){
            if(n-i<0)break;
            a[step+1]=i;
            dfs(n-i,step+1,i);
        }
    }
    return;
}