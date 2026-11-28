#include <bits/stdc++.h>
using namespace std;
#define elif else if
using i64 = long long;
/* 状态 (光标数字 d, 已输入数对 M 的余数 r)，id = d*M + r
 * 单源 BFS，起点 (0,0) 代价 0（还没输入任何数字）
 *   按一下: (d,r) -> (d,(10r+d)%M)   代价 1
 *   移动  : (d,r) -> (d',r)          代价 1，d' 与 d 相邻
 * 终点：最后一次操作一定是按键，所以
 *   ans = min{ dist[d][r] + 1 : (10r+d)%M == K }
 *   需排除空串状态 (0,0) 代价 0（按下 0 得到 0，不是正整数）
 */
const int MAXM = 1000005;
static int dist[10 * MAXM];
static int q[10 * MAXM];
static int adj[10][4], deg[10];
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int M, K;
    cin >> M >> K;

    int g[4][4] = {{7, 8, 9, -1}, {4, 5, 6, -1}, {1, 2, 3, -1}, {0, -1, -1, -1}};
    int pos[10][2];
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (g[i][j] >= 0) { pos[g[i][j]][0] = i; pos[g[i][j]][1] = j; }

    int dx[] = {-1, 1, 0, 0}, dy[] = {0, 0, -1, 1};
    for (int d = 0; d < 10; d++) {
        int x = pos[d][0], y = pos[d][1];
        deg[d] = 0;
        for (int k = 0; k < 4; k++) {
            int nx = x + dx[k], ny = y + dy[k];
            if (nx >= 0 && nx < 4 && ny >= 0 && ny < 4 && g[nx][ny] >= 0)
                adj[d][deg[d]++] = g[nx][ny];
        }
    }

    memset(dist, -1, sizeof(int) * (size_t)10 * M);
    int h = 0, t = 0;
    dist[0] = 0;                 /* (0,0) */
    q[t++] = 0;
    while (h < t) {
        int id = q[h++];
        int d = id / M, r = id % M, c = dist[id];
        /* 按一下 */
        int nr = (10 * r + d) % M;
        int nid = d * M + nr;
        if (dist[nid] < 0) { dist[nid] = c + 1; q[t++] = nid; }
        /* 移动 */
        for (int k = 0; k < deg[d]; k++) {
            int nid2 = adj[d][k] * M + r;
            if (dist[nid2] < 0) { dist[nid2] = c + 1; q[t++] = nid2; }
        }
    }

    int ans = INT_MAX;
    for (int d = 0; d < 10; d++) {
        for (int r = 0; r < M; r++) {
            int id = d * M + r;
            if (dist[id] < 0) continue;
            if (d == 0 && r == 0 && dist[id] == 0) continue;   /* 空串 */
            if ((10 * r + d) % M == K) {
                int v = dist[id] + 1;
                if (v < ans) ans = v;
            }
        }
    }
    cout << ans << '\n';
    return 0;
}
