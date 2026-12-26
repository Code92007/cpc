#include<iostream>
#include<cstring>
#include<queue>
using namespace std;
const int N=4e5+10,INF=0x3f3f3f3f;
int t,n,m,dis[N],w[N],pre[N];
int dx[4]={1,0,-1,0},dy[4]={0,1,0,-1};
string s[N];
int f(int x,int y){
    return x*m+y;
}
bool in(int x,int y){
    return x>=0 && x<n && y>=0 && y<m;
}
bool upd(int &x,int y){
    if(x>y){
        x=y;
        return 1;
    }
    return 0;
}
void bfs(){
    for(int i=0;i<n;++i){
        for(int j=0;j<m;++j){
            int u=f(i,j);
            if(s[i][j]=='#'){
                w[u]=0;
                continue;
            }
            bool ban=0;
            for(int k=0;k<4;++k){
                int ni=i+dx[k],nj=j+dy[k];
                if(!in(ni,nj))continue;
                ban|=(s[ni][nj]=='#');
            }
            if(!ban)w[u]=1;
        }
    }
    deque<int>q;
    for(int i=0;i<n;++i){
        int u=f(i,0);
        if(w[u]==INF)continue;
        dis[u]=w[u];
        if(!w[u])q.push_front(u);
        else q.push_back(u);
    }
    while(!q.empty()){
        int u=q.front();q.pop_front();
        int x=u/m,y=u%m;
        for(int dx:{-1,1}){
            for(int dy:{-1,1}){
                int nx=x+dx,ny=y+dy,v=f(nx,ny);
                if(!in(nx,ny))continue;
                if(dis[v]>dis[u]+w[v]){
                    dis[v]=dis[u]+w[v];
                    pre[v]=u;
                    if(!w[v])q.push_front(v);
                    else q.push_back(v);
                }
            }
        }
    }
    int ans=INF,pos=-1;
    for(int i=0;i<n;++i){
        int u=f(i,m-1);
        if(upd(ans,dis[u])){
            pos=u;
        }
    }
    if(pos==-1){
        cout<<"NO"<<endl;
        return;
    }
    for(;~pos;pos=pre[pos]){
        int x=pos/m,y=pos%m;
        s[x][y]='#';
    }
    cout<<"YES"<<endl;
    for(int i=0;i<n;++i){
        cout<<s[i]<<endl;
    }
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>t;
    while(t--){
        cin>>n>>m;
        for(int i=0;i<n;++i){
            cin>>s[i];
            for(int j=0;j<m;++j){
                int u=f(i,j);
                dis[u]=w[u]=INF;
                pre[u]=-1;
            }
        }
        bfs();
    }
    return 0;
}
