#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef pair<ull,ull> P;
const int N=2e5+5;

int h,w,n,d[N];
P f[N][3],s;
ll ans;
map<P,int>mp;

void add(int x,int y,int k){
    if(x<1 || x>=h || y<1 || y>=w)return;
    int id=(x-1)*(w-1)+y,v=d[id];
    d[id]=(v+k)%3;
    s.first^=f[id][v].first^f[id][d[id]].first;
    s.second^=f[id][v].second^f[id][d[id]].second;
}

int main(){
    scanf("%d%d%d",&h,&w,&n);
    mt19937_64 rng(19260817);
    int m=(h-1)*(w-1);
    for(int i=1;i<=m;++i){
        for(int j=1;j<=2;++j){
            f[i][j]={rng(),rng()};
        }
    }
    mp[s]=1;
    for(int i=1;i<=n;++i){
        int x,y;
        scanf("%d%d",&x,&y);
        add(x,y,1);
        add(x-1,y,2);
        add(x,y-1,2);
        add(x-1,y-1,1);
        ans+=mp[s]++;
    }
    printf("%lld\n",ans);
    return 0;
}
