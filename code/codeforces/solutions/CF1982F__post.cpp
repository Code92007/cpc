#include<iostream>
#include<cstring>
#include<vector>
#include<set>
#include<algorithm>
using namespace std;
using LL = long long;

int main(){

#ifdef LOCAL
    freopen("data.in", "r", stdin);
    freopen("data.out", "w", stdout);
#endif

    cin.tie(0);
    cout.tie(0);
    ios::sync_with_stdio(0);

    int T;
    cin >> T;
    while(T--){
        int n;
        cin >> n;
        vector<int> a(n + 1);
        for(int i = 1; i <= n; i++) cin >> a[i];
        multiset<int> s, s1, s2;
        for(int i = 1; i + 1 <= n; i++){
            if (a[i] > a[i + 1]){
                s.insert(i);
                s1.insert(a[i]);
                s2.insert(a[i + 1]);
            }
        }

        auto add = [&](int x){
            if (x - 1 >= 1 and a[x - 1] > a[x]){
                s.insert(x - 1);
                s1.insert(a[x - 1]);
                s2.insert(a[x]);
            }
            if (x + 1 <= n and a[x] > a[x + 1]){
                s.insert(x);
                s1.insert(a[x]);
                s2.insert(a[x + 1]);
            }
        };

        auto del = [&](int x){
            if (x - 1 >= 1 and a[x - 1] > a[x]){
                s.erase(x - 1);
                s1.erase(s1.find(a[x - 1]));
                s2.erase(s2.find(a[x]));
            }
            if (x + 1 <= n and a[x] > a[x + 1]){
                s.erase(x);
                s1.erase(s1.find(a[x]));
                s2.erase(s2.find(a[x + 1]));
            }
        };

        auto get = [&](){
            if (s.empty()){
                cout << -1 << ' ' << -1 << '\n';
                return;
            }
            int L = *s.begin();
            int R = *s.rbegin() + 1;
            {
                int mn = *s2.begin();
                cout << int(upper_bound(a.begin() + 1, a.begin() + L + 1, mn) - a.begin()) << ' ';
            }
            {
                int mx = *s1.rbegin();
                cout << int(lower_bound(a.begin() + R, a.end(), mx) - a.begin() - 1) << '\n';
            }
        };

        get();

        int q;
        cin >> q;
        while(q--){
            int x, y;
            cin >> x >> y;
            del(x);
            a[x] = y;
            add(x);
            get();
        }

    }

}
