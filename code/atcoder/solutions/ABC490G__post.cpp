#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int M=9;
const ll INF=0x3f3f3f3f3f3f3f3fll;
int n,m,p[M],w[M];
vector<int>a[M];
vector<ll>s[M];
struct node{
    int l,r,x;
}st[M];
int cnt(int c,int x){
    return upper_bound(a[c].begin(),a[c].end(),x)-a[c].begin();
}
int median(int u,int v,int l,int r){
    int k=(w[v]-w[u-1]+1)/2,res=r;
    while(l<=r){
        int mid=l+(r-l)/2,sum=0;
        for(int i=u;i<=v;++i){
            sum+=cnt(p[i],mid+w[i-1]);
        }
        if(sum>=k)res=mid,r=mid-1;
        else l=mid+1;
    }
    return res;
}
ll cost(int c,int x){
    int k=cnt(c,x),len=a[c].size();
    ll l=1ll*k*x-s[c][k];
    ll r=s[c][len]-s[c][k]-1ll*(len-k)*x;
    return l+r;
}
ll sol(){
    int top=0;
    for(int i=1;i<=m;++i){
        int c=p[i],len=a[c].size();
        w[i]=w[i-1]+len;
        int l=i,x=a[c][(len-1)/2]-w[i-1];
        while(top && st[top].x>x){
            l=st[top].l;
            x=median(l,i,x,st[top].x);
            --top;
        }
        st[++top]={l,i,x};
    }
    ll ans=0;
    for(int i=1;i<=top;++i){
        for(int j=st[i].l;j<=st[i].r;++j){
            ans+=cost(p[j],st[i].x+w[j-1]);
        }
    }
    return ans;
}
int main(){
    scanf("%d",&n);
    for(int i=1;i<=n;++i){
        int x,c;
        scanf("%d%d",&x,&c);
        a[c].push_back(x);
    }
    for(int c=1;c<=8;++c){
        if(a[c].empty())continue;
        p[++m]=c;
        sort(a[c].begin(),a[c].end());
        s[c].push_back(0);
        for(int i=0;i<(int)a[c].size();++i){
            a[c][i]-=i;
            s[c].push_back(s[c].back()+a[c][i]);
        }
    }
    ll ans=INF;
    do{
        ans=min(ans,sol());
    }while(next_permutation(p+1,p+m+1));
    printf("%lld\n",ans);
}
