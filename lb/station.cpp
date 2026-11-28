#include <bits/stdc++.h>
using namespace std;
#define elif else if
using i64 = long long;
const int N=1e6+5;
int n,m,a[N],vis[N],dist[N],h,t,gen;
int b[N],q[N];
void bfs(int sx,int sy){
    h=t=0;
    ++gen;
    int s=sx*m+sy;
    vis[s]=gen; dist[s]=0;
    q[t++]=s;
    while(h<t){
        int id=q[h++];
        int x=id/m,y=id%m;
        int nd=dist[id]+1;
        if(y>0){   int u=id-1; if(vis[u]!=gen&&a[u]!=2){ vis[u]=gen; dist[u]=nd; q[t++]=u; } }
        if(y+1<m){ int u=id+1; if(vis[u]!=gen&&a[u]!=2){ vis[u]=gen; dist[u]=nd; q[t++]=u; } }
        if(x>0){   int u=id-m; if(vis[u]!=gen&&a[u]!=2){ vis[u]=gen; dist[u]=nd; q[t++]=u; } }
        if(x+1<n){ int u=id+m; if(vis[u]!=gen&&a[u]!=2){ vis[u]=gen; dist[u]=nd; q[t++]=u; } }
    }
    for(int i=0;i<n*m;i++) if(dist[i]>b[i]) b[i]=dist[i];
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n>>m;
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            char c;
            cin>>c;
            if(c=='V'){
                a[i*m+j]=1;
            }
            elif(c=='.'){
                a[i*m+j]=0;
            }
            elif(c=='#'){
                a[i*m+j]=2;
            }
        }
    }
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            if(a[i*m+j]==1) bfs(i,j);
        }
    }
    int mi=INT_MAX;
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            if(a[i*m+j]!=2&&b[i*m+j]<mi) mi=b[i*m+j];
        }
    }
    vector<pair<int,int>> ans;
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            if(a[i*m+j]!=2&&b[i*m+j]==mi) ans.push_back({i+1,j+1});
        }
    }
    cout<<ans.size()<<'\n';
    for(auto &p:ans) cout<<p.first<<' '<<p.second<<'\n';
    return 0;
}
