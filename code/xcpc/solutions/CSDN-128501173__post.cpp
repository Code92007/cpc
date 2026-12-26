#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
int n,a[N],b[N],c[N],d[N],pos[N];
bool vis[N];
bool solve(){
    if(n==2){
        return a[1]<=b[1] && a[2]<=b[2];
    }
    sort(a+1,a+n+1);
    sort(b+1,b+n+1);
    for(int i=1;i<=n;++i){
        if(a[i]>b[i])return 0;
    }
    for(int i=2;i<=n;++i){
        if(a[i]==a[i-1])return 1;
        if(b[i]==b[i-1])return 1;
        if(a[i-1]<=b[i] && a[i]<=b[i-1])return 1;
    }
    for(int i=1;i<=n;++i){
        c[i]=lower_bound(a+1,a+n+1,c[i])-a;
        pos[c[i]]=i;
        d[i]=lower_bound(b+1,b+n+1,d[i])-b;
    }
    int cnt=0;
    for(int i=1;i<=n;++i){
        if(vis[i])continue;
        cnt++;
        for(int j=i;!vis[j];j=pos[d[j]]){
            vis[j]=1;
        }
    }
    return cnt>1;
}
int main(){
    cin>>n;
    for(int i=1;i<=n;++i){
        cin>>a[i];c[i]=a[i];
    }
    for(int i=1;i<=n;++i){
        cin>>b[i];d[i]=b[i];
    }
    cout<<(solve()?"Yes":"No")<<endl;
    return 0;
}
