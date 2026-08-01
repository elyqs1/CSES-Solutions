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
const int  maxn  = 5e2 + 9;
const int  Inf   = 2e9 + 7;
const ll   Infll = 1e18 + 9;
const ll   Mod   = 1e9 + 7;
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
int n, m;
bool type[5];
char a[maxn][maxn];

void solve() {
    int n, m; cin >> n >> m;
    for (int i=0; i<=n; i++) a[i][0] = '#';
    for (int i=0; i<=m; i++) a[0][i] = '#';

    for (int i=1; i<=n; i++) {
        for (int j=1; j<=m; j++) cin >> a[i][j];
    }

    for (int i=1; i<=n; i++) {
        for (int j=1; j<=m; j++) {
            mem(type, false);
            type[a[i-1][j]-'A'] = true;
            type[a[i][j-1]-'A'] = true;
            type[a[i][j]-'A'] = true;
            for (char ch='A'; ch<='D'; ch++) {
                if (!type[ch-'A']) {
                    a[i][j] = ch;
                    break;
                }
            }
        }
    }
    for (int i=1; i<=n; i++) {
        for (int j=1; j<=m; j++) cout << a[i][j]; cout << el;
    }
}

signed main() {
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); 
    io("task"); 

    solve();
    
    return (0 ^ 0);
}