#include <bits/stdc++.h>
using namespace std;
#define elif else if
using i64 = long long;
const int N=5e3+5;
int n,a[N][N],vis[N][N];
int px[]={0,1,0,-1},py[]={1,0,-1,0};
struct node{
    int x=0,y=0,cnt=0;
};
void bfs(){
    deque<node> q;
    q.push_front({1,1,0});
    vis[1][1]=1;
    while(!q.empty()){
        int x=q.front().x,y=q.front().y,ci=q.front().cnt;
        if(x==n&&y==n){
            cout<<ci;
            return;
        }
        q.pop_front();
        for(int i=0;i<4;i++){
            int nx=x+px[i],ny=y+py[i];
            if(nx>=1&&nx<=n&&ny>=1&&ny<=n&&a[nx][ny]==a[x][y]&&vis[nx][ny]==0){
                q.push_front({nx,ny,ci});
                vis[nx][ny]=1;
            }
            if(nx>=1&&nx<=n&&ny>=1&&ny<=n&&a[nx][ny]!=a[x][y]&&vis[nx][ny]==0){
                q.push_back({nx,ny,ci+1});
                vis[nx][ny]=1;
            }
        }
    }
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n;
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++){
            char c;
            cin>>c;
            a[i][j]=c-'0';
            vis[i][j]=0;
        }
    }
    bfs();
    return 0;
}