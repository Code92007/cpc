#include<iostream>
#include<cstdio>
#include<vector>
#include<map>
#include<set>
#include<queue>
#include<algorithm>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef double db;
typedef pair<int,int> P;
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
const int N=1e6+10;
vector<P>a,b,c;
int n;
string s[N];
P cal(string &x){
    int mn=0,sum=0;
    for(auto &v:x){
        if(v=='(')sum++;
        else sum--;
        mn=min(mn,sum);
    }
    return P(mn,sum);
}
bool sol(){
    int tot=0;
    rep(i,1,n){
        cin>>s[i];
        P x=cal(s[i]);
        //cout<<"x.fi:"<<x.fi<<" x.se"<<x.se<<endl;
        if(x.fi>=0 && x.se>=0)a.pb(x);
        else if(x.fi<0 && x.se>=0)b.pb(x);
        else c.pb(x);
        tot+=x.se;
    }
    if(tot)return 0;
    sort(b.begin(),b.end(),[&](P a,P b){return a.fi>b.fi;});
    sort(c.begin(),c.end(),[&](P a,P b){return min(a.fi,a.se+b.fi)>min(b.fi,b.se+a.fi);});
    for(auto &x:a)tot+=x.se;
    //cout<<"tot:"<<tot<<endl;
    for(auto &x:b){
        if(x.fi+tot<0)return 0;
        tot+=x.se;
    }
    for(auto &x:c){
        if(x.fi+tot<0)return 0;
        tot+=x.se;
    }
    return 1;
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin>>n;
    cout<<(sol()?"Yes":"No")<<endl;
    return 0;
}
