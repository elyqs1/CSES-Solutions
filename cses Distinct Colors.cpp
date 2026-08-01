#include       <bits/stdc++.h>
//#include       <ext/pb_ds/assoc_container.hpp>
//#include       <ext/pb_ds/tree_policy.hpp> 
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
#define             ll   long long
#define             vl   vector<ll> 
#define             vi   vector<int> 
#define            pll   pair<ll, ll>
#define            pii   pair<int, int>
template<class T> bool   maximize(T &a, const T &b) { return (a < b ? a = b, 1 : 0); }
template<class T> bool   minimize(T &a, const T &b) { return (a > b ? a = b, 1 : 0); }
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
#define          io(x)   if (fopen(x".inp","r")) {freopen(x".inp","r",stdin),freopen(x".out","w",stdout);}
#define   wish_no_bugs   {End=clock();cerr<<"Time: "<<(float)(End-Begin)/CLOCKS_PER_SEC<<"s"<<el;}    
#define      mem(c, x)   memset(c, x, sizeof(c))
#define       gcd(a,b)   (__gcd((ll)a,(ll)b))
#define       lcm(a,b)   (1LL*a*b/gcd(a,b))
#define         all(c)   c.begin(), c.end()
#define       bit(i,j)   ((i >> j) & 1)
#define             ub   upper_bound 
#define             lb   lower_bound
#define             pb   push_back
#define             se   second     
#define             fi   first
#define             el   '\n'
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/       
using namespace std; 
//using namespace __gnu_pbds;
//typedef tree<int, null_type, less<int>, rb_tree_tag,tree_order_statistics_node_update> ordered_set;   
//#pragma  GCC optimize("O3,unroll-loops")
//#pragma  GCC target("avx2,bmi,bmi2,popcnt,lzcnt")    
const int  base  = 311;
const int  maxn  = 2e5 + 2;
const int  Inf   = 2e9 + 7;
const ll   Infll = 1e18 + 9;
const ll   Mod   = 1e9 + 7;
ll sqr(ll a) {  return (a)*(a);  }
int dx[8] = {0, 1, 0,-1, 1, 1,-1,-1};
int dy[8] = {1, 0,-1, 0, 1,-1,-1, 1};
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/ 
int in[maxn], out[maxn], bit[maxn], pos[maxn], n, c[maxn], cnt = 0;
vi a[maxn], q[maxn];
map<int,int> last;
 
struct FenwickTree
{
    void update(int x, int val) {
        for (; x<=n; x += x&-x) bit[x] += val;
    }
 
    int get(int x) {
        int res = 0;
        for (; x; x -= x&-x) res += bit[x];
        return res;
    }
} fen;
 
void euler(int u, int par) {
    in[u] = ++cnt;
    pos[cnt] = u;
 
    for (int v :a[u]) {
        if (v == par) continue;
        euler(v, u);
    }
    out[u] = cnt;
    q[cnt].pb(u);
}
 
void solve()
{
    cin >> n;
    for (int i=1; i<=n; i++) cin >> c[i];
 
    for (int i=1; i<n; i++) {
        int x,y; cin >> x >> y;
        a[x].pb(y);
        a[y].pb(x);
    }
 
    euler(1, 1);
 
    int res[n + 1];
    for (int i=1; i<=n; i++) {
        fen.update(i, 1);
        
        int lst = last[c[pos[i]]];
        if (lst) fen.update(lst, -1);
 
        for(int x : q[i]) {
            res[x] = fen.get(i) - fen.get(in[x] - 1);
        }
        last[c[pos[i]]] = i;
    }
 
    for (int i=1; i<=n; i++) cout << res[i] << ' ';
    
 
}
 
signed main()
{
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); clock_t Begin = clock(), End;
    io("task"); 
 
    solve();
   
    wish_no_bugs;
    return (0 ^ 0);
}