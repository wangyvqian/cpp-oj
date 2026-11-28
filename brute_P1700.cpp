// P1700 暴力/标准答案：验证生成的数据，并输出 .out
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (!(cin >> n)) return 0;
    vector<vector<int>> rev(n + 1);
    vector<int> fa(n + 1);
    for (int i = 1; i <= n; i++) fa[i] = i;
    function<int(int)> find = [&](int x) { return fa[x] == x ? x : fa[x] = find(fa[x]); };
    for (int i = 0, a, b; i < n - 1; i++) {
        cin >> a >> b;
        if (a < 1 || a > n || b < 1 || b > n || a == b) {
            cerr << "invalid edge\n";
            return 2;
        }
        if (find(a) == find(b)) {
            cerr << "cycle / duplicate edge\n";
            return 2;
        }
        fa[find(a)] = find(b);
        rev[b].push_back(a);  // 反向边：从 b 能反向走到 a，即 a 能到达 b
    }
    vector<int> seen(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        fill(seen.begin(), seen.end(), 0);
        vector<int> st{i};
        seen[i] = 1;
        int cnt = 1;
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            for (int v : rev[u])
                if (!seen[v]) seen[v] = 1, cnt++, st.push_back(v);
        }
        if (cnt == n) {
            cout << i << '\n';
            return 0;
        }
    }
    cout << -1 << '\n';
    return 0;
}
