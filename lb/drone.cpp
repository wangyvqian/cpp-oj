#include <bits/stdc++.h>
using namespace std;
#define elif else if
using i64 = long long;
const int N=5e3+5;
int n,a[N][N],vis[N][N],h,t;
int px[]={0,1,0,-1},py[]={1,0,-1,0};
struct node{
    int x,y,cnt;
}q[N];
void bfs(){
    while(h<t){
        int x=q[h].x,y=q[h].y,cnt=q[h].cnt;
        for(int i=0;i<4;i++){
            int nx=x+px[i],ny=y+py[i];
            if(nx>=1&&nx<=n&&ny>=1&&ny<=n){
                if(a[nx][ny]==a[x][y]&&cnt<vis[nx][ny]){
                    q[t],x=nx,q[t].y=ny,q[t].cnt=cnt;
                    vis[nx][ny]=cnt;
                    t++;
                }
                elif(a[nx][ny]!=a[x][y]&&cnt+1<vis[nx][ny]){
                    q[t],x=nx,q[t].y=ny,q[t].cnt=cnt;
                    vis[nx][ny]=cnt+1;
                    t++;
                }
            }
        }
        h++;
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
            vis[i][j]=1e9;
        }
    }
    vis[1][1]=0;
    bfs();
    cout<<vis[n][n];
    return 0;
}