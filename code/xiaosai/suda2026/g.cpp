//#include<bits/stdc++.h>
#include<iostream>
#include<cstdio>
#include<vector>
#include<cmath>
#include<algorithm>
#include<random>
#include<map>
#include<unordered_map>
#include<set>
#define ll long long
#define ull unsigned ll
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef double db;
#define fi first
#define se second
#define pb push_back
#define dbg(x) cerr<<(#x)<<":"<<x<<" ";
#define dbg2(x) cerr<<(#x)<<":"<<x<<endl;
#define SZ(a) (int)(a.size())
#define sci(a) scanf("%d",&(a))
#define pt(a) printf("%d",a);
#define pte(a) printf("%d\n",a)
#define ptlle(a) printf("%lld\n",a)
#define debug(...) fprintf(stderr, __VA_ARGS__)
using namespace std;
const int N=5e3+10;
int n,q,p;
ll mx;
map<string,ll>mp;
string s;
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin>>n>>q;
    rep(i,1,n){
        cin>>s>>p;
        mp[s]=p;
        mx=max(mx,1ll*p);
    }
    while(q--){
        cin>>s;
        if(s[0]=='R'){
            string pre,now;
            cin>>pre>>now;
            if(mp.count(pre)){
                mp[now]=mp[pre];
                mp.erase(pre);
            }
        }
        else if(s[0]=='A'){
            string name;
            int add;
            cin>>name>>add;
            mp[name]+=add;
            mx=max(mx,mp[name]);
        }
        else{
            cout<<mx<<endl;
        }
    }
    for(auto &x:mp){
        cout<<x.fi<<" "<<x.se<<endl;
    }
    return 0;
}