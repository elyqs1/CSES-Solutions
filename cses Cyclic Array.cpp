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
const int  maxn  = 4e5 + 9;
const int  Inf   = 2e9 + 7;
const ll   Infll = 1e18 + 9;
const ll   Mod   = 1e9 + 7;
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
int n, a[maxn], jump[maxn][21], len, res;
ll k;

void solve() {
    cin >> n >> k;
    for (int i=1; i<=n; i++) cin >> a[i];
    for (int i=1; i<n; i++) a[n+i] = a[i];

    len = n;
    n += n - 1;

    int l = 1;
    ll sum = a[1];
    for (int i=1; i<=n; i++) {
        sum -= a[i-1];
        while (l < n && sum + a[l+1] <= k) {
            l++;
            sum += a[l];
        }
        jump[i][0] = l;
    }

    for (int x=1; (1 << x) <= n; x++) {
        for (int i=1; i<=n; i++) {
            if (jump[i][x-1] + 1 > n)
                jump[i][x] = n + 1;
            else
                jump[i][x] = jump[jump[i][x-1]+1][x-1];
        }
    }

    res = Inf; 
    for (int r=len; r<=n; r++) {
        int l = r - len + 1, cnt = 0;
        for (int i=__lg(n); i>=0; i--) {
            if (jump[l][i] <= r) {
                l = jump[l][i] + 1;
                cnt += (1 << i);
            }
        }
        minimize(res, cnt + (l <= r));
    }
    cout << res;
}

signed main() {
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); 
    io("task"); 

    solve();
    
    return (0 ^ 0);
}