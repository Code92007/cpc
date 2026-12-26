// Problem: G - 16 Integers
// Contest: AtCoder - AtCoder Beginner Contest 336
// URL: https://atcoder.jp/contests/abc336/tasks/abc336_g
// Memory Limit: 1024 MB
// Time Limit: 2000 ms
//
// Powered by CP Editor (https://cpeditor.org)

#include<bits/stdc++.h>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef double db;
typedef pair<ll,int> P;
#define fi first
#define se second
#define pb push_back
#define dbg(x) cerr<<(#x)<<":"<<x<<" ";
#define dbg2(x) cerr<<(#x)<<":"<<x<<endl;
#define SZ(a) (int)(a.size())
#define sci(a) scanf("%d",&(a))
#define scll(a) scanf("%lld",&(a))
#define pt(a) printf("%d",a);
#define pte(a) printf("%d\n",a)
#define ptlle(a) printf("%lld\n",a)
#define debug(...) fprintf(stderr, __VA_ARGS__)
const int N=1e6+10,M=16,K=8,mod=998244353;
int t,fac[N],x[M],b[K][K],in[K],out[K],par[K];
int find(int x){
	return par[x]==x?x:par[x]=find(par[x]);
}
void merge(int x,int y){
	x=find(x),y=find(y);
	if(x==y)return;
	par[y]=x;
}
int modpow(int x,int n,int mod){
	int res=1;
	for(;n;n>>=1,x=1ll*x*x%mod){
		if(n&1)res=1ll*res*x%mod;
	}
	return res;
}
// 求解行列式时模数不是质数，没法求逆元，这时只能利用辗转消除法进行高斯消元
// 矩阵的秩
int Gauss(vector<vector<int> >&a,int n){
	//printf("x:%d\n",x);
    int ans=1;
    //swap(a[0],a[x]);
    for(int i=2;i<=n;i++){
        for(int j=i;j<=n;j++){
            if(!a[i][i] && a[j][i]){
                swap(a[i],a[j]);
                ans=mod-ans;
                break;
            }
        }
        ans=1ll*ans*a[i][i]%mod;
        for(int j=1;j<=n;j++){
            if(i==j || !a[j][i])continue;
            int t=1ll*a[j][i]*modpow(a[i][i],mod-2,mod)%mod;
            for(int k=1;k<=n;k++){
                a[j][k]=(a[j][k]-1ll*t*a[i][k]%mod+mod)%mod;
            }
        }
    }
    return ans;
}
void sol(){
	rep(i,0,15){
		b[i>>1][i&7]=x[i];
	}
	int res=0;
	rep(i,0,7){
		rep(j,0,7){
			b[j][i]++;//欧拉路径->欧拉回路
			bool ok=1;
			memset(in,0,sizeof in);
			memset(out,0,sizeof out);
			rep(k,0,7)par[k]=k;
			rep(k,0,7){
				rep(l,0,7){
					in[l]+=b[k][l];
					out[k]+=b[k][l];
					if(b[k][l])merge(k,l);
					//if(b[k][l])printf("i:%d j:%d k:%d l:%d b:%d\n",i,j,k,l,b[k][l]);
				}
			}
			rep(k,0,7){
				if(!in[k] && !out[k])continue;//孤立点，只是要求遍历所有边时，可忽略
				if(in[k]!=out[k])ok=0;//判出入度
				if(find(k)!=find(i))ok=0;//判连通
				//printf("i:%d j:%d k:%d in:%d out:%d\n",i,j,k,in[k],out[k]);
			}
			if(!ok){
				b[j][i]--;
				continue;
			}
			int bs=1;//deg[i]
			rep(k,0,7){
				if(!in[k])continue;
				bs=1ll*bs*fac[in[k]-1]%mod;//\prod (deg[i]-1)
			}
			vector<vector<int>>a(K+1,vector<int>(K+1,0));
			vector<int>to(K+1,0);
			int id=0;
			rep(k,0,7){
				if(in[k])to[k]=++id;
			}
			rep(k,0,7){ // 基尔霍夫矩阵
				a[to[k]][to[k]]=in[k];
				rep(l,0,7){
					if(!to[l])continue;
					a[to[k]][to[l]]-=b[k][l];
					//printf("%d ",a[k][l]);
				}
			}
			int rank=Gauss(a,id);//求基尔霍夫矩阵的秩
			//printf("i:%d j:%d bs:%d rk:%d\n",i,j,bs,rank);
			bs=1ll*bs*rank%mod;
			rep(k,0,15){
				bs=1ll*bs*modpow(fac[x[k]],mod-2,mod)%mod;//去重
			}
			res=(res+bs)%mod;
			b[j][i]--;
		}
	}
	printf("%d\n",res);
}
void init(){
	fac[0]=1;
	rep(i,1,N-1)fac[i]=1ll*fac[i-1]*i%mod;
}
int main(){
	init();
	rep(i,0,15)sci(x[i]);
	sol();
	return 0;
}
