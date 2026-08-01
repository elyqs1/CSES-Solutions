#include             <bits/stdc++.h>
    
#define             ll   long long
#define            pll   pair<ll, ll>
#define            pii   pair<int, int>
#define          io(x)   if (fopen(x".inp","r")) {freopen(x".inp","r",stdin),freopen(x".out","w",stdout);}
#define      mem(c, x)   memset(c, x, sizeof(c))
#define         all(c)   c.begin(), c.end()
#define       bit(i,j)   ((i >> j) & 1)
#define             pb   push_back
#define             se   second     
#define             fi   first
#define             el   '\n'
using namespace std;  

template<class X, class Y> bool maximize(X &a, const Y &b) { return (a < b ? a = b, 1 : 0); }
template<class X, class Y> bool minimize(X &a, const Y &b) { return (a > b ? a = b, 1 : 0); }

int dx[8] = {0, 1, 0,-1, 1, 1,-1,-1};
int dy[8] = {1, 0,-1, 0, 1,-1,-1, 1};
const int  maxn  = 2e6 + 9;
const int  Inf   = 2e9 + 7;
const ll   Infll = 1e18 + 9;
const ll   Mod   = 1e9 + 7;
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
int n, inv[maxn], fact[maxn];

int bpow(int a, int b) {
      if (b==0) return 1;
      int x =  bpow(a, b/2);
      x = (1ll * x*x) % Mod;
      if (b&1) return (1ll * x * a) % Mod;
      return x;
}
int C(int n, int k) {
    return 1ll * fact[n] * (1ll * inv[n-k] * inv[k] % Mod) % Mod;
}
void solve() {
    cin >> n;
    if (n & 1) return void(cout << 0);
    n /= 2;

    /*
        dp(n) : number of bracket sequences with n pairs of bracket
        dp(n) = sum(dp(i) * dp(n-i-1))
    */

    int mx = 2 * n + 1;
    fact[0] = 1;
    for (int i=1; i<=mx; i++) {
        fact[i] = 1ll * fact[i-1] * i % Mod;
    }
    inv[mx] = bpow(fact[mx], Mod-2);
    for (int i=mx; i>0; i--) {
        inv[i-1] = 1ll * inv[i] * i % Mod;
    }
    cout << 1ll * C(2 * n, n) * bpow(n + 1, Mod-2) % Mod;
}

signed main() {
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); 
    io("task"); 

    solve();
    
    return (0 ^ 0);
}