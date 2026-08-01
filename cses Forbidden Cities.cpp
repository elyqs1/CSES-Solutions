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
const int  maxn  = 2e5 + 2;
const int  Inf   = 2e9 + 7;
const ll   Infll = 1e18 + 9;
const ll   Mod   = 1e9 + 7;
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
vector<int> adj[maxn], initAdj[maxn];
int low[maxn], num[maxn], cnt, n, m, q, idBCC[maxn], numBCC;
stack<pair<int,int>> st;
 
vector<vector<int>> lstBcc;
bool arti[maxn];
 
void dfs(int u, int par) {
    int child = 0;
    num[u] = low[u] = ++cnt;
 
    for (int v : initAdj[u]) {
        if (v == par) continue;
        if (!num[v]) {
            st.push({u, v});
            dfs(v, u);
            child++;
 
            if (num[u] <= low[v]) 
            {
                set<int> s;
 
                while (true) {
                    pair<int, int> e = st.top(); st.pop();
                    s.insert(e.fi);
                    s.insert(e.se);
                    if (e == make_pair(u, v) || e == make_pair(v, u)) break;
                }
 
                vector<int> vecBcc;
                for (int x : s) {
                    vecBcc.push_back(x);
                }
                lstBcc.push_back(vecBcc);
            }
            // check CUT
            if (u == par) {
                arti[u] |= child > 1;
            } else
                arti[u] |= num[u] <= low[v];
 
            minimize(low[u], low[v]);
        } else
        if (num[v] < num[u]) {
            minimize(low[u], num[v]);
            st.push({u, v});
        }
    }
}
 
namespace LCA
{
    int lg2[maxn], an[maxn][21], h[maxn];
 
    void dfs(int u) {
        for (int v : adj[u]) {
            if (an[u][0] == v) continue;
            h[v] = h[u] + 1;
            an[v][0] = u;
            for (int x=1; x<=lg2[numBCC]; x++)
                an[v][x] = an[an[v][x-1]][x-1];
            dfs(v);
        }
    }
    int lca(int u, int v) {
        if (h[u] < h[v]) swap(u, v);
        int diff = h[u] - h[v];
        for (int i=0; i<=lg2[diff]; i++) {
            if (bit(diff, i)) u = an[u][i];
        }
        if (u == v) return u;
        for (int i=lg2[h[u]]; i>=0; i--) {
            if (an[u][i] != an[v][i])  {
                v = an[v][i];
                u = an[u][i];
            }
        }
        return an[u][0];
    }
    void build() {
        for (int i=2; i<=numBCC; i++) lg2[i] = lg2[i/2] + 1;
        for (int i=1; i<=numBCC; i++) 
            if (!h[i])
                dfs(i);
    }
}
 
bool C_belAllPath(int a, int b, int c) {
    int lcaAB = LCA::lca(a, b);
    int lcaAC = LCA::lca(a, c);
    int lcaBC = LCA::lca(b, c);
    
    return (lcaAB == lcaBC && lcaAC == c) || (lcaAB == lcaAC && lcaBC == c);   
}
void solve() {
    cin >> n >> m >> q;
 
    for (int i=1; i<=m; i++) {
        int x,y; cin >> x >> y;
        initAdj[x].push_back(y);
        initAdj[y].push_back(x);
    }
    for (int i=1; i<=n; i++) 
        if (!num[i])
            dfs(i, i);
 
    for (int i=1; i<=n; i++) {
        if (arti[i]) idBCC[i] = ++numBCC;
    }
 
    for (int i=1; i<=(int)lstBcc.size(); i++) {
        numBCC++;
        for (int u : lstBcc[i-1]) {
            if (arti[u]) {
                adj[numBCC].push_back(idBCC[u]);
                adj[idBCC[u]].push_back(numBCC);
            } else
                idBCC[u] = numBCC;
        }
    }
    for (int i=1; i<=numBCC; i++) {
        sort(all(adj[i]));
        adj[i].resize(unique(all(adj[i])) - adj[i].begin());
    }
 
    LCA::build();
    while (q--) {
        int a, b, c; cin >> a >> b >> c;
        if (a == c || b == c || (arti[c] && C_belAllPath(idBCC[a], idBCC[b], idBCC[c]))) 
            cout << "NO" << el; 
        else 
            cout << "YES" << el;
    }
}
 
signed main() {
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); clock_t Begin = clock(), End;
    io("task"); 
 
    solve();
    
    TimeRun; return (0 ^ 0);
}