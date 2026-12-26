// #include<bits/stdc++.h>
#include<iostream>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef double db;
typedef pair<ll,ll> P;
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
const int N=1e5+10,M=20,INF=0x3f3f3f3f;
int t,n,k,a[N],b[N],mx[N][M],lg[N];
ll sum[N];
void init(){
    for(int i=2;i<N;++i){
        lg[i]=lg[i>>1]+1;
    }
}
//最大值的最左位置
void ST(int n){
    for(int i=1;i<=n;++i)mx[i][0]=b[i];
	for(int len=1;(1<<len)<=n;++len){
		for(int i=1;i+(1<<len)-1<=n;++i){
			mx[i][len]=max(mx[i][len-1],mx[i+(1<<(len-1))][len-1]);
		}
	}
}
int RMQ(int l,int r){
	int k=lg[r-l+1];
    return max(mx[l][k],mx[r-(1<<k)+1][k]);
}
ll cal(int l,int r){
    return sum[r]-sum[l-1];
}
bool ok(int v){
    rep(i,1,n-1){
        int w=v-(n-i),p=RMQ(i+1,n);//[2,2,2,>=2] [i,p] b[l]=b[l+1]=...=b[p-1]<=b[p] [i,p-1)拔高,p不变
        if(p<w)continue;
        int l=i+1,r=n;//>=w的最左位置
        while(l<=r){
            int mid=(l+r)/2;
            if(RMQ(i+1,mid)>=w)r=mid-1;
            else l=mid+1;
        }
        if(cal(i,l-1)+k>=1ll*(l-i)*w){
            return 1;
        }
    }
    return 0;
}
int sol(){
	int ans=0;
	rep(i,1,n){
        ans=max(ans,a[i]);
        b[i]=a[i]-(n-i);
        sum[i]=sum[i-1]+b[i];
    }
    ST(n);
    int l=ans+1,r=ans+k;
    while(l<=r){
        int mid=(l+r)/2;
        if(ok(mid))l=mid+1;
        else r=mid-1;
    }
	return r;
}
int main(){
    init();
	sci(t);
	rep(j,1,t){
		sci(n),sci(k);
		rep(i,1,n)sci(a[i]);
        pte(sol());
	}
	return 0;
}
/*
3
31 1
99999997 99999997 99999997 99999997 99999997 99999999 100000000 99999999 100000000 100000000 99999998 99999999 100000000 99999997 99999998 99999998 99999999 100000000 99999998 100000000 99999998 100000000 99999997 99999997 99999997 99999998 100000000 99999997 99999998 99999997 100000000
*/
