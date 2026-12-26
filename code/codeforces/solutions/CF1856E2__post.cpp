#include <bits/stdc++.h>
using namespace std;
const int N=1000013;
typedef long long ll;
vector<int>mp[N];
int p[N],sz[N];
ll ans=0;
vector<int>sizes;
int tot=0;
int c[1010];
template<int LEN>void solve(){
    if(LEN<=tot){solve<min(N,LEN<<1)>();return;}
    bitset<LEN>B;B[0]=1;
    const int SB=(int)sqrtl(tot);
    vector<int>size2;
    for(auto s:sizes)
        if(s<SB)c[s]++;
        else size2.push_back(s);

   for(int i=1;i<SB;i++)if(c[i]){
    	int w=(c[i]-1)/2;
    	if(i*2>=SB){
    		for(int j=1;j<=w;++j){
    			size2.push_back(i*2);
    		}
    	}
    	else{
    		c[i*2]+=w;
    	}
    	c[i]=1+(c[i]-1)%2;
 	    for(int j=1;j<=c[i];++j)size2.push_back(i);
 	    c[i]=0;
    }
    for(auto s:size2)B|=B<<s;
    ll mx=0;
    for(int i=0;i<=tot;i++)if(B[i])mx=max(mx,(ll)(tot-i)*i);
    ans+=mx;
}
void dfs(int x,int fa){
    sz[x]=1;
    for(auto i:mp[x])if(i^fa)dfs(i,x),sz[x]+=sz[i];
    for(auto i:mp[x])if(i^fa)sizes.push_back(sz[i]);
    tot=sz[x]-1;
    for(auto s:sizes)if(s>=tot/2){
        ans+=(ll)s*(tot-s);sizes.clear();
        return;
    }
    solve<1>(), sizes.clear();
}

void solve(){
    int n=1000000;
    cin>>n;
    for(int i=2;i<=n;i++){
        cin>>p[i];
        mp[p[i]].push_back(i);
    }
    dfs(1,0);
    cout<<ans<<'\n';
}

signed main() {
    cin.tie(nullptr);ios::sync_with_stdio(false);
    int T=1;
    //cin>>T;
    while(T--)solve();
}
