#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if(!(cin >> n >> m)) return 0;
    vector<string> g(n);
    for(auto &s : g) cin >> s;

    const int V = n * m;
    vector<int> far(V, 0);      // 到最远监测站的距离
    vector<int> d(V, 0);        // 本轮 BFS 的距离
    vector<int> stamp(V, 0);    // 时间戳，免去每轮 fill
    vector<int> q(V);
    int gen = 0;

    for(int si = 0; si < n; si++)
    for(int sj = 0; sj < m; sj++){
        if(g[si][sj] != 'V') continue;
        ++gen;
        int h = 0, t = 0;
        int s = si * m + sj;
        d[s] = 0; stamp[s] = gen; q[t++] = s;
        while(h < t){
            int id = q[h++];
            int x = id / m, y = id % m;
            int nd = d[id] + 1;
            if(y > 0     && g[x][y-1] != '#' && stamp[id-1] != gen){ stamp[id-1] = gen; d[id-1] = nd; q[t++] = id-1; }
            if(y + 1 < m && g[x][y+1] != '#' && stamp[id+1] != gen){ stamp[id+1] = gen; d[id+1] = nd; q[t++] = id+1; }
            if(x > 0     && g[x-1][y] != '#' && stamp[id-m] != gen){ stamp[id-m] = gen; d[id-m] = nd; q[t++] = id-m; }
            if(x + 1 < n && g[x+1][y] != '#' && stamp[id+m] != gen){ stamp[id+m] = gen; d[id+m] = nd; q[t++] = id+m; }
        }
        for(int id = 0; id < V; id++) if(d[id] > far[id]) far[id] = d[id];
    }

    int best = INT_MAX;
    for(int i = 0; i < n; i++)
        for(int j = 0; j < m; j++)
            if(g[i][j] != '#') best = min(best, far[i*m+j]);

    vector<pair<int,int>> ans;
    for(int i = 0; i < n; i++)
        for(int j = 0; j < m; j++)
            if(g[i][j] != '#' && far[i*m+j] == best) ans.push_back({i+1, j+1});

    cout << ans.size() << '\n';
    for(auto &p : ans) cout << p.first << ' ' << p.second << '\n';
    return 0;
}
