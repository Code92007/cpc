#include <bits/stdc++.h>
#define endl '\n'
#define ll long long
#define vint vector<int>
#define pii pair<int, int>
#define rep(i, a, b) for (int i = int(a); i < int(b); i++)
#define rng(i, a, b) for (int i = int(a); i <= int(b); i++)
#define per(i, a, b) for (int i = int(b) - 1; i >= int(a); i--)
#define gnr(i, a, b) for (int i = int(b); i >= int(a); i--)
using namespace std;
#define MT
#ifdef MT
void flip(int& c)
{
    c=!c;
}

const int M = 1e9+7;

void solve()
{
    mt19937_64 rnd((unsigned int) chrono::steady_clock::now().time_since_epoch().count());
    int n, m;
    cin >> n >> m;
    vector<string> mp(n);
    vector<uint64_t> ran(n);
    ll t = 1;
    rep(i, 0, n)
    {
        cin >> mp[i];
        ran[i]=rnd();
    }

    map<uint64_t, int> cnt;
    pair<int, pair<int,int>> ans = { 0, {0, 0} };
    rep(i, 0, m)
    {
        uint64_t hash=0;
        vint state(n);
        if (mp[0][i] == '0'){
            state[0] = 1;
            hash+=ran[0];
        }
        rep(j, 1, n)
        {
            if (mp[j][i] == '1') {
                state[j] = 1;
                hash+=ran[j];
            }
        }
        ans = max(ans, { ++cnt[hash], {i,0}});
        rep(j, 1, n)
        {
            hash+=(!state[j-1])*ran[j-1]-state[j-1]*ran[j-1];
            flip(state[j - 1]);
            hash+=(!state[j])*ran[j]-state[j]*ran[j];
            flip(state[j]);
            ans = max(ans, { ++cnt[hash], {i,j}});
        }
    }
    cout << ans.first << endl;
    auto [x,y] = ans.second;
    //cout<<x<<':'<<y<<endl;
    rep(j,0,n){
    	bool b = mp[j][x]-'0';
    	if((b&&(j!=y)) || ((!b)&&(j==y))){
    		cout<<1;
    	}else{
    		cout<<0;
    	}
    }
    cout<<endl;
}
#endif

int main(void)
{
    std::ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

#ifdef MT
    int t;
    cin >> t;
    rep(i, 0, t) solve();
#endif
}
