#include     <bits/stdc++.h>
// #include <ext/pb_ds/assoc_container.hpp>
// #include <ext/pb_ds/tree_policy.hpp>
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
#define             ll   long long
#define            pll   pair<ll, ll>
#define            pii   pair<int, int>
template<class T> bool   maximize(T &a, const T &b) { return (a < b ? a = b, 1 : 0); }
template<class T> bool   minimize(T &a, const T &b) { return (a > b ? a = b, 1 : 0); }
#define          io(x)   if (fopen(x".inp","r")) {freopen(x".inp","r",stdin),freopen(x".out","w",stdout);}
#define      mem(c, x)   memset(c, x, sizeof(c))
#define         all(c)   c.begin(), c.end()
#define       bit(i,j)   ((i >> j) & 1)
#define             pb   push_back
#define             se   second     
#define             fi   first
#define             el   '\n'
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
using namespace std;  
// using namespace __gnu_pbds;
// typedef tree<int, null_type, less<int>, rb_tree_tag,tree_order_statistics_node_update> ordered_set;   
// #pragma  GCC optimize("O3,unroll-loops")
// #pragma  GCC target("avx2,bmi,bmi2,popcnt,lzcnt")
int dx[8] = {0, 1, 0,-1, 1, 1,-1,-1};
int dy[8] = {1, 0,-1, 0, 1,-1,-1, 1};
const int  maxn  = 1e3 + 2;
const int  Inf   = 2e9 + 7;
const ll   Infll = 1e18 + 9;
const ll   Mod   = 1e9 + 7;
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
int n, m, dis[maxn][maxn], dis2[maxn][maxn];
char a[maxn][maxn];
pii trace[maxn][maxn];
queue<pii> q, monster;

void build_monster()
{
    while (monster.size()) {
        int x = monster.front().fi, y = monster.front().se; monster.pop();
        for (int z=0; z<4; z++) {
            int curx = dx[z] + x, cury = dy[z] + y;
            if (curx < 1 || cury < 1 || curx > n || cury > m || dis[curx][cury] != Inf || a[curx][cury] == '#') continue;
            dis[curx][cury] = dis[x][y] + 1;
            monster.push({curx, cury});
        }
    }
}

void build_path()
{
    while (q.size()) {
        int x = q.front().fi, y = q.front().se; q.pop();
        for (int z=0; z<4; z++) {
            int curx = dx[z] + x, cury = dy[z] + y;
            if (curx < 1 || cury < 1 || curx > n || cury > m || dis2[curx][cury] != Inf || a[curx][cury] != '.') continue;
            dis2[curx][cury] = dis2[x][y] + 1;
            trace[curx][cury] = {x, y};
            q.push({curx, cury});
        }
    }
}

void Trace(int x, int y)
{
    pii cur = {x, y};
    stack<char> res;
    while (cur.fi) {
        pii par = trace[cur.fi][cur.se];
        if (par.fi == 0) break;
        if (cur.fi == par.fi + 1) {
            res.push('D');
        } else
        if (cur.fi == par.fi - 1) {
            res.push('U');
        } else
        if (cur.se == par.se - 1) {
            res.push('L');
        } else
            res.push('R');
        cur = par;
    }
    cout << res.size() << el;
    while (res.size()) cout << res.top(), res.pop();
}

void solve()
{
    cin >> n >> m;
    for (int i=1; i<=n; i++)
        for (int j=1; j<=m; j++) {
            dis[i][j] = dis2[i][j] = Inf;
            trace[i][j] = {0, 0};
        }

    for (int i=1; i<=n; i++)
        for (int j=1; j<=m; j++) {
            cin >> a[i][j];
            if (a[i][j] == 'M') monster.push({i, j}), dis[i][j] = 0; else
            if (a[i][j] == 'A') q.push({i, j}), dis2[i][j] = 0;
        }       

    build_monster();
    build_path();


    for (int j=1; j<=m; j++)
        if (dis2[n][j] < dis[n][j]) {
            cout << "YES" << el;
            Trace(n, j);
            return;
        }

    for (int j=1; j<=n; j++)
        if (dis2[j][m] < dis[j][m]) {
            cout << "YES" << el;
            Trace(j, m);
            return;
        }

    for (int j=1; j<=m; j++)
        if (dis2[1][j] < dis[1][j]) {
            cout << "YES" << el;
            Trace(1, j);
            return;
        }

    for (int j=1; j<=n; j++)
        if (dis2[j][1] < dis[j][1]) {
            cout << "YES" << el;
            Trace(j, 1);
            return;
        }
    
    cout << "NO" << el;
    

}

signed main()
{
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); 
    io("task"); 

    solve();
    
    return (0 ^ 0);
}