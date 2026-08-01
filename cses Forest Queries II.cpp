#include       <bits/stdc++.h>
//#include       <ext/pb_ds/assoc_container.hpp>
//#include       <ext/pb_ds/tree_policy.hpp>
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
#define             db   double
#define             ll   long long
#define             vl   vector<ll> 
#define             vi   vector<int> 
#define            ldb   long double 
#define            pll   pair<ll, ll>
#define           plll   pair<ll, pll>
#define            pii   pair<int, int>
#define           piii   pair<int, pii> 
#define            ull   unsigned long long
template<class T> bool   maximize(T &a, const T &b) { return (a < b ? a = b, 1 : 0); }
template<class T> bool   minimize(T &a, const T &b) { return (a > b ? a = b, 1 : 0); }
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
#define          io(x)   if (fopen(x".inp","r")){freopen(x".inp","r",stdin),freopen(x".out","w",stdout);}
#define        TimeRun   {End = clock();cerr<<"Time run: "<<(float)(End-Begin)/CLOCKS_PER_SEC<<"s"<< el;}    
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
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/    
/*                                                                                                     */ 
/*           Author :  HuyQuang._ < VNG Speacialized High School :3>                                   */                                   
 
using namespace std; 
//using namespace __gnu_pbds;
//typedef tree<int, null_type, less<int>, rb_tree_tag,tree_order_statistics_node_update> ordered_set;
/* ordered_set :    order_of_key(k) count_num_element < k
                    find_by_order(k) K-th element in set  */  
 
//#pragma GCC optimize("O3,unroll-loops")
//#pragma GCC target("avx2,bmi,bmi2,popcnt,lzcnt")      
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
//const  ll  Inf = (ll)1e18 + 9;
const int  Inf  = 2e9 + 7;
const int  maxn = 1e3 + 9;
const int  base = 311;
const  ll  Mod  = 1e9 + 7;
ll sqr(ll a) {  return (a)*(a);  }
int dx[8] = {0, 1, 0,-1, 1, 1,-1,-1};
int dy[8] = {1, 0,-1, 0, 1,-1,-1, 1};
/*~~~~~~~~~~~ [......] ~~~~~~~~~~~~*/ 
 
    int bit[maxn][maxn], n, q;
 
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
 
struct FenwickTree
{
    void update(int x, int yy, int val) {
        for (; x<=n; x += x&-x) 
            for (int y = yy; y<=n; y += y&-y)
                bit[x][y] += val;
    }
 
    int get(int x, int yy) {
        int res = 0;
        for (; x; x -= x&-x) 
            for (int y = yy; y; y -= y&-y)
                res += bit[x][y];
        return res;
    }
} fen;
 
void solve()
{
    cin >> n >> q;
    mem(bit, 0);
    bool tree[n + 1][n + 1]; mem(tree, 0);
 
    for (int i=1; i<=n; i++)
        for (int j=1; j<=n; j++) {
            char x; cin >> x;
            if (x == '*') fen.update(i, j, 1), tree[i][j] = 1;
        }
 
    while (q--) {
        int type; cin >> type;
        if (type == 1) {
            int x,y; cin >> x >> y;
            if (tree[x][y]) fen.update(x, y, -1); else fen.update(x, y, 1);
            tree[x][y] ^= 1;
        } else {
            int x1,y1,x2,y2; cin >> x1 >> y1 >> x2 >> y2;
            cout << fen.get(x2, y2) - fen.get(x2, y1-1) - fen.get(x1-1, y2) + fen.get(x1-1, y1-1) << el;
        }
    }
 
 
    
 
}
 
signed main()
{
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); clock_t Begin = clock(), End;
    io("task"); 
 
    solve();
   
    TimeRun; 
    return (0 ^ 0);
}
 
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~[ TheEnd ]~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/