#include <cstdio>
#include <cstring>
#include <vector>
using namespace std;
const int MAXN = 5005, S = MAXN + 2;
static unsigned char g[S * S];                      /* 25MB */
static unsigned long long vis[(S * S) / 64 + 2];    /* 3MB 位图 */
static inline bool getv(int i){ return (vis[i >> 6] >> (i & 63)) & 1ULL; }
static inline void setv(int i){ vis[i >> 6] |= 1ULL << (i & 63); }

int main(){
    int n;
    if(scanf("%d", &n) != 1) return 0;
    static char line[MAXN + 4];
    for(int i = 1; i <= n; i++){
        if(scanf("%s", line) != 1) return 0;
        memcpy(g + i * S + 1, line, n);
    }
    memset(g, 0xFF, S);
    memset(g + (n + 1) * S, 0xFF, S);
    for(int i = 1; i <= n; i++){ g[i * S] = 0xFF; g[i * S + n + 1] = 0xFF; }

    const int st = S + 1, ed = n * S + n;
    if(st == ed){ puts("0"); return 0; }

    vector<int> cur, nxt, stk;
    cur.reserve(1024); nxt.reserve(1024); stk.reserve(1024);
    cur.push_back(st);
    int ans = 0;

    while(!cur.empty()){
        size_t w = 0;
        for(size_t i = 0; i < cur.size(); i++)
            if(!getv(cur[i])){ setv(cur[i]); cur[w++] = cur[i]; }
        cur.resize(w);
        if(cur.empty()) break;

        nxt.clear();
        bool edNext = false;
        for(size_t i = 0; i < cur.size(); i++){
            stk.clear();
            stk.push_back(cur[i]);
            while(!stk.empty()){
                int c = stk.back(); stk.pop_back();
                unsigned char col = g[c];
                int nb[4] = { c - 1, c + 1, c - S, c + S };
                for(int k = 0; k < 4; k++){
                    int v = nb[k];
                    if(g[v] == 0xFF || getv(v)) continue;
                    if(g[v] == col){ setv(v); stk.push_back(v); }
                    else { if(v == ed) edNext = true; nxt.push_back(v); }
                }
            }
        }
        if(getv(ed)){ printf("%d\n", ans); return 0; }
        if(edNext){ printf("%d\n", ans + 1); return 0; }
        cur.swap(nxt);
        ans++;
    }
    puts("-1");
    return 0;
}
