#include             <bits/stdc++.h>
    
#define             ll   long long
#define          io(x)   if (fopen(x".inp","r")) {freopen(x".inp","r",stdin),freopen(x".out","w",stdout);}
#define        TimeRun   {End=clock();cerr<<"Time run: "<<(float)(End-Begin)/CLOCKS_PER_SEC<<"s"<<el;}
#define      mem(c, x)   memset(c, x, sizeof(c))
#define         all(c)   c.begin(), c.end()
#define       bit(i,j)   ((i >> j) & 1)
#define             se   second     
#define             fi   first
#define             el   '\n'
using namespace std;  

template<class X, class Y> bool maximize(X &a, const Y &b) { return (a < b ? a = b, 1 : 0); }
template<class X, class Y> bool minimize(X &a, const Y &b) { return (a > b ? a = b, 1 : 0); }

int dx[8] = {0, 1, 0,-1, 1, 1,-1,-1};
int dy[8] = {1, 0,-1, 0, 1,-1,-1, 1};
const int  maxn  = 2e5 + 3;
const int  Inf   = 2e9 + 7;
const ll   Infll = 1e18 + 9;
const ll   Mod   = 1e9 + 7;
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
vector<int> adj[maxn];
int sz[maxn], n, q, value[maxn], pos[maxn], curchain, curpos, st[maxn << 2], an[maxn],
    headchain[maxn], chain[maxn], nodeWithPos[maxn];

void prepare(int u, int par) {
    sz[u] = 1;
    for (int v : adj[u]) {
        if (v == par) continue;
        an[v] = u;
        prepare(v, u);
        sz[u] += sz[v];
    }
}
struct SegmentTree
{
    void build(int id, int l, int r) 
    {
        if (l == r) {
            st[id] = value[nodeWithPos[l]];
            return;
        }

        int mid = l + r >> 1; 
        build(id << 1, l, mid);
        build(id << 1|1, mid + 1, r);

        st[id] = max(st[id << 1], st[id << 1|1]);
    }
    void update(int id, int l, int r, int u, int v, int val) 
    {
        if (l > v || r < u) return;
        if (l == r) {
            st[id] = val;
            return;
        }

        int mid = l + r >> 1; 
        update(id << 1, l, mid, u, v, val);
        update(id << 1|1, mid + 1, r, u, v, val);

        st[id] = max(st[id << 1], st[id << 1|1]);
    }

    int get(int id, int l, int r, int u, int v) 
    {
        if (l > v || r < u) return 0; 
        if (l >= u && r <= v) return st[id];

        int mid = l + r >> 1; 
        int get1 = get(id << 1, l, mid, u, v);
        int get2 = get(id << 1|1, mid + 1, r, u, v);

        return max(get1, get2); 
    }
} seg;
void HLD(int u, int par) {

    chain[u] = curchain;
    if (headchain[curchain] == 0) headchain[curchain] = u;
    pos[u] = ++curpos;
    nodeWithPos[curpos] = u;

    int bigChild = 0;
    for (int v : adj[u]) {
        if (v == par) continue;
        if (!bigChild || sz[bigChild] < sz[v]) {
            bigChild = v;
        }
    }

    if (bigChild) 
        HLD(bigChild, u);

    for (int v : adj[u]) {
        if (v == par || v == bigChild) continue;
        curchain++;
        HLD(v, u); 
    }
}
int lca(int u, int v) {
    while (chain[u] != chain[v]) {
        if (chain[u] > chain[v]) {
            u = an[headchain[chain[u]]];
        } else
            v = an[headchain[chain[v]]];
    }
    if (pos[u] < pos[v]) return u;
    return v;
}
int getPath(int u, int v) {
    int res = 0, LCA = lca(u, v);
    while (chain[u] != chain[LCA]) {
        maximize(res, seg.get(1, 1, n, pos[headchain[chain[u]]], pos[u]));
        u = an[headchain[chain[u]]];
    }

    while (chain[v] != chain[LCA]) {
        maximize(res, seg.get(1, 1, n, pos[headchain[chain[v]]], pos[v]));
        v = an[headchain[chain[v]]];
    }
    if (pos[u] < pos[v])
        maximize(res, seg.get(1, 1, n, pos[u], pos[v]));
    else
        maximize(res, seg.get(1, 1, n, pos[v], pos[u]));
    return res;
}
void solve() {
    cin >> n >> q;
    for (int i=1; i<=n; i++) cin >> value[i];

    for (int i=1; i<n; i++) {
        int x,y; cin >> x >> y;
        
        adj[x].push_back(y);
        adj[y].push_back(x);
    }
    prepare(1, 1);
    HLD(1, 1);
    seg.build(1, 1, n);
    while (q--) {
        int type, s; cin >> type >> s;
        if (type == 1) {
            int x; cin >> x;
            seg.update(1, 1, n, pos[s], pos[s], x);
        } else {
            int t; cin >> t;
            cout << getPath(s, t) << ' ';
        }
    }
}

signed main() {
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); clock_t Begin = clock(), End;
    io("task"); 

    solve();
    
    TimeRun; return (0 ^ 0);
}