#include <bits/stdc++.h>
using namespace std;
#define elif else if
using i64 = long long;
int nl[100005],a[10005],b[10005],p[10005],m[10005];
int N,M,ans=INT_MAX;
int bl[10005];
void dfs(int money){
    bool tool=1;
    for(int i=1;i<=N;i++){
        if(nl[i]>0)tool=0;
    }
    if(tool&&money<ans){
        ans=money;
    }
    if(money>ans)return;
    for(int i=1;i<=M;i++){
        if(bl[i]==0){
            bl[i]=1;
            for(int j=a[i];j<=b[i];j++){
                nl[j]-=p[i];
            }
            dfs(money+m[i]);
            bl[i]=0;
            for(int j=a[i];j<=b[i];j++){
                nl[j]+=p[i];
            }
        }
    }
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>N>>M;
    for(int i=1;i<=N;i++){
        int s,t,c;
        cin>>s>>t>>c;
        for(int j=s;j<=t;j++){
            nl[j]=c;
        }
    }
    for(int i=1;i<=M;i++){
        cin>>a[i]>>b[i]>>p[i]>>m[i];
    }
    dfs(0);
    cout<<ans;
    return 0;
}