#include       <bits/stdc++.h>
//#include       <ext/pb_ds/assoc_container.hpp>
//#include       <ext/pb_ds/tree_policy.hpp>
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
#define           el   '\n'
#define           fi   first
#define           se   second       
#define           ll   long long
#define           pb   push_back
#define           pf   push_front
#define           vl   vector<ll> 
#define           vi   vector<int> 
#define           lb   lower_bound
#define           ub   upper_bound 
#define          ldb   long double 
#define          pll   pair<ll, ll> 
#define         plll   pair<ll, pll>
#define          pii   pair<int, int>
#define         piii   pair<int, pii>
#define     gcd(a,b)   (__gcd(a,b))
#define     lcm(a,b)   (1LL*a*b/gcd(a,b))
#define    bit(i, j)   ((i >> j) & 1)
#define    mem(c, x)   memset(c, x, sizeof(c))
#define      TimeRun   {End = clock();cerr<<"Time run: "<< (float)(End-Begin)/CLOCKS_PER_SEC <<"s"<< el;}    
#define        io(x)   if (fopen(x".inp", "r")){ freopen(x".inp","r",stdin),freopen(x".out","w",stdout);}
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/    
 
/* Author :  HuyQuang._ < VNG Speacialized High School :3 >                                            */
 
using namespace std; 
 
//using namespace __gnu_pbds;
//typedef tree<int, null_type, less<int>, rb_tree_tag,tree_order_statistics_node_update> ordered_set;
/* ordered_set :    order_of_key(k) count_num_element < k
                    find_by_order(k) K-th element in set  */        
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
//const  ll  Inf = 1e18 + 9;
const  ll  Mod =  1e9 + 7;
const int  Inf = 2e9 + 7;
const int  maxn = 2e5 + 9;
const int  base = 311;
ll sqr(ll a) {  return (a)*(a);  }
int dx[8] = {0, 1, 0,-1, 1, 1,-1,-1};
int dy[8] = {1, 0,-1, 0, 1,-1,-1, 1};
/*~~~~~~~~~ [......] ~~~~~~~~~~*/ 
 
    int st[maxn * 4], n, q;
 
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
 
void update(int id, int l, int r, int u, int v, int val) 
{
    // down(id, l, r);
    if (l > v || r < u) return;
    if (l == r) {
 
        st[id] = val;
        // down(id, l, r);
       
        return;
    }
 
    int mid = l + r >> 1; 
    update(id << 1, l, mid, u, v, val);
    update(id << 1|1, mid + 1, r, u, v, val);
 
    st[id] = st[id << 1] + st[id << 1|1];
}
 
int get(int id, int l, int r, int u, int v, int val) 
{
    if (l > v || r < u) return 0;
    if (l == r) {
        return l;
    }
 
    int mid = l + r >> 1; 
    if (st[id<<1] >= val) return get(id<<1, l, mid, u, v, val);
    return get(id<<1|1, mid+1, r, u, v, val - st[id<<1]); 
}
 
void solve()
{
    cin >> n;
    int a[n+1];
    for (int i=1; i<=n; i++) {
        cin >> a[i];
        update(1, 1, n, i, i, 1);
    }
 
    q = n;
    while (q--) {
        int x; cin >> x; 
        int id = get(1, 1, n, 1, n, x);
        cout << a[id] << ' ';
        update(1, 1, n, id, id, 0);
    }
 
 
 
 
}
 
signed main()
{
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); clock_t Begin = clock(), End;
    io("task"); 
 
    solve();
   
    TimeRun; return (0 ^ 0);
}