#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1e5+10;
typedef pair<int,int> P;
#define fi first
#define se second
#define pb push_back
int n,m,x,y,a[N],b[N],del[N];
vector<P>g[N];
int q[N],r;
int main(){
    scanf("%d%d",&n,&m);
    for(int i=1;i<=n;++i){
        scanf("%d",&a[i]);
    }
    for(int i=1;i<=m;++i){
        scanf("%d%d",&x,&y);
        b[x]++;b[y]++;
        g[x].pb(P(y,i));
        g[y].pb(P(x,i));
    }
    for(int i=1;i<=n;++i){
        if(a[i]>=b[i]){
            q[r++]=i;
        }
    }
    for(int l=0;l<r;++l){
        int x=q[l];
        del[x]=l;
        for(P y:g[x]){
            int oth=y.fi;
            if(a[oth]>=b[oth])continue;
            if(--b[oth]==a[oth]){
                q[r++]=oth;
            }
        }
    }
    if(r!=n){
        puts("DEAD");
        return 0;
    }
    puts("ALIVE");
    for(int i=n-1;i>=0;--i){
        int x=q[i];
        for(P y:g[x]){
            if(del[y.fi]>i){
                printf("%d ",y.se);
            }
        }
    }
	return 0;
}
