#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=2e5+10,M=61;
int n,tot;
ll l,r,a[N],k[M],cnt;
void insert(ll x){
    for(int i=60;i>=0;i--){
        if(x&(1ll<<i)){
            if(k[i])x=x^k[i];
            else{
				tot++;
                k[i]=x;
                return;
            }
        }
    }
}
ll ask(ll x){
	if(x==1)return 0;
	x--;
	if(x>=(1ll<<cnt))return -1;
	ll ans=0;
	for(int i=0;i<=60;i++){
		if(k[i]){
			if(x%2)ans^=k[i];
			x/=2;
		}
	}
	return ans;
}
int main(){
 	scanf("%d%lld%lld",&n,&l,&r);
	for(int i=1;i<=n;i++){
	    scanf("%lld",&a[i]);
		insert(a[i]);
	}
	for(int i=0;i<=60;i++){
		for(int j=1;j<=i;j++){
			if(k[i]&(1ll<<(j-1)))k[i]^=k[j-1];
		}
		if(k[i])cnt++;
	}
    for(ll i=l;i<=r;++i){
        printf("%lld%c",ask(i)," \n"[i==r]);
    }
    return 0;
}
