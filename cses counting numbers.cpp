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
// int dx[8] = {0, 1, 0,-1, 1, 1,-1,-1};
// int dy[8] = {1, 0,-1, 0, 1,-1,-1, 1};
const int  maxn  = 20;
const int  Inf   = 2e9 + 7;
const ll   Infll = 1e18 + 9;
const ll   Mod   = 1e9 + 7;
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
ll dp[maxn][11][2], l, r;
int a[maxn];
 
ll fuji(int n, bool limit, int num_before, bool exit_diff_zero)
{
    if (n < 0) {
        return 1;
    }
 
    if (!limit && dp[n][num_before][exit_diff_zero] >= 0) return dp[n][num_before][exit_diff_zero];
    int maxval;
    if (limit) maxval = a[n]; else maxval = 9;
 
    ll res = 0;
    for (int i=0; i<=maxval; i++) {
        if (i != num_before || !exit_diff_zero) {
            res = (res + fuji(n-1, (limit && maxval == i), i, exit_diff_zero | i));
        }
    }
 
    if (limit) return res; 
    else return dp[n][num_before][exit_diff_zero] = res;
}
 
ll cal(ll maxval)
{
    int n = 0;
    while (maxval) {
        a[n] = maxval % 10;
        maxval /= 10;
        n++;
    }
    return fuji(n-1, 1, 0, 0);
}
 
void solve()
{
    cin >> l >> r;
    mem(dp, -1);
 
    cout << cal(r) - cal(l-1) << el;
 
}
 
signed main()
{
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); 
    io("task"); 
 
    solve();
    
    return (0 ^ 0);
}
