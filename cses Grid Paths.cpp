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

template<class T> bool   maximize(T &a, const T &b) { return (a < b ? a = b, 1 : 0); }
template<class T> bool   minimize(T &a, const T &b) { return (a > b ? a = b, 1 : 0); }

int dx[8] = {0, 1, 0,-1, 1, 1,-1,-1};
int dy[8] = {1, 0,-1, 0, 1,-1,-1, 1};
const int  maxn  = 1e5 + 9;
const int  Inf   = 2e9 + 7;
const ll   Infll = 1e18 + 9;
const ll   Mod   = 1e9 + 7;
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
string s; 
bool vst[10][10];
int ans;

void solve(int r, int c, int step) {
    vst[r][c] = true;
    if (r == 7 && c == 1) {
        if (step == 48) ans++;
        return;
    }

    if (step == 48) return;
    bool reachWall = (r == 7 && (c != 1 && !vst[r][c-1]) && (c!=7 && !vst[r][c+1])) || 
                    (r == 1 && (c != 1 && !vst[r][c-1]) && (c!=7 && !vst[r][c+1])) || 
                    (c == 7 && (r != 1 && !vst[r-1][c]) && (r!=7 && !vst[r+1][c])) || 
                    (c == 1 && (r != 1 && !vst[r-1][c]) && (r!=7 && !vst[r+1][c])) || 
                    (c>1&&c<7&&r<7&&r>1&& vst[r][c-1] && vst[r][c+1] && !vst[r+1][c] && !vst[r-1][c]) || 
                    (c>1&&c<7&&r<7&&r>1&& !vst[r][c-1] && !vst[r][c+1] && vst[r+1][c] && vst[r-1][c]);

    if (reachWall) return;

    if ((s[step] == 'D' || s[step] == '?') && r < 7 && !vst[r+1][c]) {
        solve(r+1, c, step + 1);
        vst[r+1][c] = false;
    }
    if ((s[step] == 'U' || s[step] == '?') && r > 1 && !vst[r-1][c]) {
        solve(r-1, c, step + 1);
        vst[r-1][c] = false;
    }
    if ((s[step] == 'L' || s[step] == '?') && c > 1 && !vst[r][c-1]) {
        solve(r, c-1, step + 1);
        vst[r][c-1] = false;
    }
    if ((s[step] == 'R' || s[step] == '?') && c < 7 && !vst[r][c+1]) {
        solve(r, c+1, step + 1);
        vst[r][c+1] = false;
    }
}

void solve() {
    cin >> s;
    solve(1, 1, 0);

    cout << ans;


    
}

signed main() {
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); 
    io("task"); 

    solve();
    
    return (0 ^ 0);
}

/* stuff you should look for
 * int overflow, array bounds
 * special cases (n=1?)
 * do smth instead of nothing and stay organized
 * WRITE STUFF DOWN
 * DON'T GET STUCK ON ONE APPROACH ^-^
 */