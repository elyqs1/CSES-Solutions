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
const int  maxn  = 2e5 + 9;
const int  Inf   = 2e9 + 7;
const ll   Infll = 1e18 + 9;
const ll   Mod   = 1e9 + 7;
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
stack<int>st;
int n, h[maxn], r[maxn], l[maxn];
ll res;

void solve() {
	cin >> n;
	for (int i=1; i<=n; i++) cin >> h[i];

	for (int i=1; i<=n; i++) {
		while (st.size() && h[st.top()] >= h[i]) st.pop();
		if ((int)st.size() > 0) l[i] = st.top() + 1; else l[i] = 1; 
		st.push(i);
	}

	while (st.size()) st.pop();
	for (int i=n; i>=1; i--) {
		while (st.size() && h[st.top()] >= h[i]) st.pop();
		if ((int)st.size() > 0) r[i] = st.top() - 1; else r[i] = n; 
		st.push(i);
	}

	for (int i=1; i<=n; i++) {
		maximize(res, 1ll * h[i] * (r[i] - l[i] + 1));
	}
	cout << res;

}

signed main() {
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); 
    io("task"); 

    solve();
    
    return (0 ^ 0);
}