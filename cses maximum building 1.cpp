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
#define           lb   lower_bound
#define           ub   upper_bound 
#define          vll   vector<ll> 
#define          vii   vector<int> 
#define          pll   pair<ll, ll> 
#define          pii   pair<int, int>
#define     gcd(a,b)   (__gcd(a,b))
#define     lcm(a,b)   (1LL*a*b/gcd(a,b))
#define    mem(c, x)   memset(c, x, sizeof(c))
#define      TimeRun   {End = clock();cerr<<"Time run: "<< (float)(End-Begin)/CLOCKS_PER_SEC <<"s"<< el;}    
#define        io(x)   if (fopen(x".inp", "r")){ freopen(x".inp","r",stdin),freopen(x".out","w",stdout);}
/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/         

/* Author :  BlueViolet ~~ LeQuangHuy < VNG Speacialized High School :3 > */   

using namespace std; 
//using namespace __gnu_pbds;
//typedef tree<int, null_type, less<int>, rb_tree_tag,tree_order_statistics_node_update> ordered_set;
/* ordered_set : order_of_key(k) count_num_element < k
                 find_by_order(k) K-th element in set  */        
/*~~~~~~~~~~~~~~~~~~~~~~~~~~*/
const ll Inf = 1e18 + 9;
const ll Mod =  1e9 + 7;
const ll MaxN = 1e5 + 9;
const ll base = 311;
ll sqr(ll a) {  return (a)*(a);  }
int dx[8] = {0, 1, 0,-1, 1, 1,-1,-1};
int dy[8] = {1, 0,-1, 0, 1,-1,-1, 1};
/*  |~~~~~~~ [ Var ] ~~~~~~~~|  */ 
 
  

/*  |~~~~~~~~~~~~~~~~~~~~~~~~|  */

signed main()
{
    
    ios_base::sync_with_stdio(false);  cin.tie(0); cout.tie(0); clock_t Begin = clock(), End;
    io("task"); 
    
    int n, m, res = 0; cin >> n >> m; 
    int col[m+1]; mem(col, 0);

    for (int i=1; i<=n; i++) 
    {
        for (int j=1; j<=m; j++)
        {
            char x; cin >> x; 
            if (x=='.') col[j]++; else col[j] = 0;
        }

        stack<int> s1;
        int l[m+1], r[m+1]; mem(l, 0); mem(r, 0);

        for (int j=1; j<=m; j++) {
            while (s1.size() && col[s1.top()] >= col[j]) s1.pop();
            if (!s1.size()) l[j] = 1; else l[j] = s1.top() + 1;
            s1.push(j);
        }

        stack<int> s2;

        for (int j=m; j>0; j--) {
            while (s2.size() && col[s2.top()] >= col[j]) s2.pop();
            if (!s2.size()) r[j] = m; else r[j] = s2.top() - 1;
            s2.push(j);

            res = max(res, col[j] * (r[j]-l[j]+1));
        }

    }

    cout << res ;





   
   TimeRun; return (0 ^ 0);
}