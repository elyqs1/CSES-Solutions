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
const int  maxn  = 1e6 + 9;
const int  Inf   = 2e9 + 7;
const ll   Infll = 1e18 + 9;
const ll   Mod   = 1e9 + 7;
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
int odd[maxn], even[maxn], n, vt_odd, vt_even, max_odd, max_even;
string s;

void Manacher()
{
	int l = 1, r = 0;
	for (int i=2; i<n; i++) {
		if (i <= r) {
			odd[i] = min(r - i, odd[l + (r - i)]);
		}
		while (i + odd[i] + 1 <= n && i - odd[i] - 1 > 0 && s[i+odd[i]+1] == s[i-odd[i]-1]) {
			odd[i]++;
		}
		if (i + odd[i] > r) {
			r = i + odd[i];
			l = i - odd[i];
		}
	}

	l = 1, r = 0;
	for (int i=1; i<n; i++) {
		int j = i + 1;
		if (i <= r) {
			even[i] = min(r - j + 1, even[l + (r - j)]);
		}
		while (j + even[i] <= n && i - even[i] > 0 && s[j+even[i]] == s[i-even[i]]) {
			even[i]++;
		}
		if (i + even[i] > r) {
			r = i + even[i];
			l = j - even[i];
		}
	}
}

void solve()
{
	cin >> s;
	n = s.size();
	s = ' ' + s;

	Manacher();

	for (int i=1; i<=n; i++) {
		if (maximize(max_even, even[i] * 2)) {
			vt_even = i;
		}
		if (maximize(max_odd, odd[i] * 2 + 1)) {
			vt_odd = i;
		}
	}

	if (max_odd > max_even) {
		for (int i=vt_odd - odd[vt_odd]; i<=vt_odd + odd[vt_odd]; i++)
			cout << s[i];
	} else
		for (int i=vt_even - even[vt_even] + 1; i<=vt_even + even[vt_even]; i++)
			cout << s[i];



}

signed main()
{
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); 
    io("task"); 

    solve();
    
    return (0 ^ 0);
}