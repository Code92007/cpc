//#include<bits/stdc++.h>
#include<bits/stdc++.h>
#include<iostream>
#include<cstdio>
#include<vector>
#include<map>
#include<set>
using namespace std;
using namespace std;
typedef long long ll;
const int N=1e7+10,mod=1e9+7;
bool ok[N];
int pr[N],phi[N],c;
int t,n;
int f(int x){
    return 1ll*x*x%mod*x%mod;
}
void sieve(){
    phi[1]=1;
	for(ll i=2;i<N;++i){
		if(!ok[i]){
			pr[c++]=i;
			phi[i]=i-1;
		}
		for(int j=0;j<c;++j){
			if(1ll*i*pr[j]>=N)break;
			ok[i*pr[j]]=1;
			if(i%pr[j]==0){
				phi[i*pr[j]]=phi[i]*pr[j];
				break; 
			}
			else phi[i*pr[j]]=phi[i]*(pr[j]-1);
		}
	}
}
int main(){ 
    sieve();
    scanf("%d",&t);
    while(t--){
        scanf("%d",&n);
        int ans=0,m=2*n;
        for(int d=1;d<=m;++d){
            int w,a=n/d,b=2*n/d;
            if(d&1)w=f(a);
            else w=f(a)+f(b-a);
            ans=(ans+1ll*phi[d]*w%mod)%mod;
        }
        printf("%d\n",ans);
    }
    return 0;
}