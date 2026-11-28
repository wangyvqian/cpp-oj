#include <bits/stdc++.h>
using namespace std;
#define elif else if
using i64 = long long;
const int N=2e5+5;
int n,m,a[N],vis[N],px[]={1,0,-1,0},py[]={0,1,0,-1},h,t;
int b[N];
struct node{
    int x,y,cnt;
}q[N];
void bfs(){
    while(h<t){
        int x=q[h].x,y=q[h].y,ci=q[h].cnt;
        h++;
        for(int i=0;i<4;i++){
            int nx=x+px[i];
            int ny=y+py[i];
            if(nx>=0&&nx<n&&ny>=0&&ny<m&&vis[nx*m+ny]==0&&a[nx*m+ny]!=2){
                vis[nx*m+ny]=1;
                q[t].x=nx,q[t].y=ny,q[t].cnt=ci+1;
                b[nx*m+ny]=q[t].cnt;
                t++;
            }
        }
    }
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
                vis[i*m+j]=1;
                a[i*m+j]=1;
                q[t].x=i,q[t].y=j,q[t].cnt=0;
                b[i*m+j]=0;
                t++;
            }
            elif(c=='.'){
                a[i*m+j]=0;
            }
            elif(c=='#'){
                vis[i*m+j]=1;
                a[i*m+j]=2;
            }
        }
    }
    bfs();
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            cout<<b[i*m+j];
        }
        cout<<'\n';
    }
    return 0;
}
