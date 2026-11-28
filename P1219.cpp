#include<bits/stdc++.h>
using namespace std;
#define elif else if
using i64 = long long;
int n,ans=0,re[15];
bool col[15],diag1[30],diag2[30];
void dfs(int a);
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n;
    dfs(1);
    cout<<ans<<'\n';
    return 0;
}
void dfs(int a){
    if(a>n){
        if(ans<3){
            for(int i=1;i<=n;i++)cout<<re[i]<<' ';
            cout<<'\n';
        }
        ans++;
        return;
    }
    for(int i=1;i<=n;i++){
        if(col[i]||diag1[a+i]||diag2[a-i+n])continue;
        col[i]=diag1[a+i]=diag2[a-i+n]=true;
        re[a]=i;
        dfs(a+1);
        col[i]=diag1[a+i]=diag2[a-i+n]=false;
    }
}