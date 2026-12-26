
#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
#include<algorithm>
#include<set>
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
const int N=1e5+10,M=3e6+10;
int t,n,a[N];
ll k;
int tr[M][2],cnt,num[M];
void init(){
    cnt=0;
    memset(tr[0],0,sizeof tr[0]);
    num[0]=0;
}
void add(int x){
    int rt=0;
	for(int i=30;i>=0;--i){
        int v=x>>i&1;
		if(!tr[rt][v]){
            tr[rt][v]=++cnt;
            num[cnt]=0;
            memset(tr[cnt],0,sizeof tr[cnt]);
        }
		rt=tr[rt][v];
        num[rt]++;
	}
}
void del(int x){
    int rt=0;
	for(int i=30;i>=0;--i){
        int v=x>>i&1;
		rt=tr[rt][v];
        num[rt]--;
	}
}
bool ok(int mid){//(a[i]^a[j])>=mid 即不存在(a[i]^x)<mid的x 单调性 双指针
    ll ans=0;
    init();
    int now=1;
    rep(i,1,n){
        int rt=0;
        for(int j=30;j>=0;--j){
            int v=a[i]>>j&1,w=mid>>j&1,x=v^w;
            if(w==1){//0^0<1 1^1<1
                while(now<i && tr[rt][v] && num[tr[rt][v]]>0){
                    del(a[now++]);
                }
            }
            if(!tr[rt][x])break;
            rt=tr[rt][x];
        }
        ans+=i-now;
        //printf("mid:%d i:%d now:%d ans:%lld\n",mid,i,now,ans);
        add(a[i]);
        if(ans>=k)return 1;
    }
    return 0;
}
int main(){
    sci(t);
    while(t--){
        scanf("%d%lld",&n,&k);
        k=1ll*n*(n-1)/2-k+1;
        rep(i,1,n)sci(a[i]);
        int l=0,r=(1<<30)-1;
        while(l<=r){
            int mid=l+(r-l)/2;
            if(ok(mid))l=mid+1;
            else r=mid-1;
        }
        pte(r);
    }
    return 0;
}
