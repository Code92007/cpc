#include<bit/stdc++.h>
using namespace std;
#define fi first
#define se second
typedef long long ll;
typedef pair<int,int> P;
const int N=27*27,M=N*27;
int n,u,v,w,cnt[N];
ll dis[N],a[M],mx;
string s;
bool vis[N];
int f(string x){
    int n=x.size(),ans=0;
    for(int i=0;i<n;++i){
        int v=x[i]=='#'?0:(x[i]-'a'+1);
        ans=ans*27+v;
    }
    return ans;
}
bool spfa(int s){
    for(int i=0;i<N;++i)dis[i]=-1e18;
    mx=-1e18;
	queue<int>q;
	vis[s]=cnt[s]=1;
    dis[s]=0;
    q.push(s);
	while(!q.empty()){
		int u=q.front();
		q.pop();
        if(u!=s)mx=max(mx,dis[u]);//非空
		vis[u]=0;
		for(int i=1;i<=26;++i){
            int nu=u*27+i,v=nu%N;//## -> #a -> ab
            ll w=a[i]+(v/27?a[v]:0)+(nu/N?a[nu]:0);//第一个字母是#的，一定不包含代价
			if(dis[v]<dis[u]+w){
				dis[v]=dis[u]+w;
				cnt[v]=cnt[u]+1;
				if(cnt[v]>N)return 1;
				if(!vis[v]){
					q.push(v);
					vis[v]=1;
				}
			}
		}
	}
	return 0;
}
int main(){
    cin>>n;
    for(int i=1;i<=n;++i){
        cin>>s>>w;
        int m=s.size();
        a[f(s)]=w;
    }
    if(spfa(f("##")))cout<<"Infinity"<<endl;
    else cout<<mx<<endl;
	return 0;
}
