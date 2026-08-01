#include     		<bits/stdc++.h>
	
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
int res;
bool usedCol[21], SeDiagonal[21], FiDiagonal[21];
char a[10][10];

void fuji(int row) {
	if (row == 9) {
		res++;
		return;
	}
	for (int i=1; i<=8; i++) {
		if (a[row][i] == '*' || usedCol[i] || FiDiagonal[i + row] || SeDiagonal[i - row + 8])
			continue;
		usedCol[i] = FiDiagonal[i + row] = SeDiagonal[i - row + 8] = 1;
		fuji(row + 1);
		usedCol[i] = FiDiagonal[i + row] = SeDiagonal[i - row + 8] = 0;
	}
}

void solve() {
	for (int i=1; i<=8; i++) {
		for (int j=1; j<=8; j++) cin >> a[i][j];
	}

	fuji(1);
	cout << res;
}

signed main() {
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); 
    io("task"); 

    solve();
    
    return (0 ^ 0);
}