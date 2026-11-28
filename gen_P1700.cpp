// P1700 数据生成器：输出一棵 N 个点的有向树（N-1 条有向边）
// 用法: gen <shape> <n> <dir> <seed>
//   shape: random | chain | star | binary | caterpillar | broom
//   dir  : random | in | out | mixed
// 例:   gen random 100 random 1 > P1700.in
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    string shape = argc > 1 ? argv[1] : "random";
    int n = argc > 2 ? atoi(argv[2]) : 100;
    string dir = argc > 3 ? argv[3] : "random";
    unsigned seed = argc > 4 ? (unsigned)strtoul(argv[4], nullptr, 10) : 1;
    mt19937 rng(seed);

    vector<pair<int, int>> edges;  // (parent, child)，先以 1 为根建树
    if (shape == "random") {
        for (int v = 2; v <= n; v++) edges.push_back({(int)(rng() % (v - 1)) + 1, v});
    } else if (shape == "chain") {
        for (int v = 2; v <= n; v++) edges.push_back({v - 1, v});
    } else if (shape == "star") {
        for (int v = 2; v <= n; v++) edges.push_back({1, v});
    } else if (shape == "binary") {
        for (int v = 2; v <= n; v++) edges.push_back({v / 2, v});
    } else if (shape == "caterpillar") {
        int spine = max(1, n / 2);
        for (int v = 2; v <= spine; v++) edges.push_back({v - 1, v});
        for (int v = spine + 1; v <= n; v++) edges.push_back({(int)(rng() % spine) + 1, v});
    } else if (shape == "broom") {
        int handle = max(1, n / 2);
        for (int v = 2; v <= handle; v++) edges.push_back({v - 1, v});
        for (int v = handle + 1; v <= n; v++) edges.push_back({handle, v});
    } else {
        cerr << "unknown shape: " << shape << "\n";
        return 1;
    }

    // 随机重标号，避免答案总是 1
    vector<int> perm(n + 1);
    for (int i = 1; i <= n; i++) perm[i] = i;
    shuffle(perm.begin() + 1, perm.end(), rng);

    vector<pair<int, int>> out;  // 有向边
    for (auto [p, v] : edges) {
        int a = perm[p], b = perm[v];
        if (dir == "in") {
            out.push_back({b, a});
        } else if (dir == "out") {
            out.push_back({a, b});
        } else if (dir == "mixed") {
            if (rng() % 100 < 85) out.push_back({b, a});
            else out.push_back({a, b});
        } else {  // random
            if (rng() & 1) out.push_back({a, b});
            else out.push_back({b, a});
        }
    }
    shuffle(out.begin(), out.end(), rng);

    stringstream ss;
    ss << n << '\n';
    for (auto [a, b] : out) ss << a << ' ' << b << '\n';
    cout << ss.str();
    return 0;
}
