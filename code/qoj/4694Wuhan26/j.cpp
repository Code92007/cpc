#include<bits/stdc++.h>
using namespace std;
typedef pair<int,int> P;
const int N=2e5+10;
int t,n,a[N],b[N];
map<int,int>qa,qb;
bool sol(){
    qa.clear();
    qb.clear();
    for(int i=1;i<=n;++i){
        qa[a[i]]++;
        qb[b[i]]++;
    }
    vector<P>wait;
    for(auto &x:qb){
        int v=x.first,cnt=x.second;
        wait.push_back({v-cnt,v});
    }
    sort(wait.begin(),wait.end());
    int up=0;
    for(auto &x:wait){
        int need=x.first,v=x.second;
        int w=qb[v];
        if(need<=up)up+=w;
        else if(qa[v]<w)return 0;
    }
    return 1;
}
int main(){
    scanf("%d",&t);
    while(t--){
        scanf("%d",&n);
        for(int i=1;i<=n;++i){
            scanf("%d",&a[i]);
        }
        for(int i=1;i<=n;++i){
            scanf("%d",&b[i]);
        }
        puts(sol()?"YES":"NO");
    }
    return 0;
}