#include <bits/stdc++.h>
using namespace std;
#define elif else if
using i64 = long long;
int n,a,b,too=0;
bool tool[100005];
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin>>n;
    n--;
    for(int i=1;i<=n;i++)cin>>a>>b,tool[a]=1;
    for(int i=1;i<=n+1;i++){
        if(tool[i]==0){
            if(too!=0){
                cout<<-1;
                return 0;
            }
            else too=i;
        }
    }
    cout<<too;
    // cout<<-1;
    return 0;
}