#include<iostream>
#include<cstdio>
#include<cstring>
using namespace std;
const int maxn=2e4+5;
int n,m,par[maxn];
bool color[3];
void init(int n)
{
    for(int i=0;i<n;++i)
        par[i]=i;
}
int find(int x)
{
    return par[x]==x?x:par[x]=find(par[x]);
}
void unite(int x,int y)
{
    x=find(x),y=find(y);
    if(x==y)return;
    if(x<y)par[y]=x;
    else par[x]=y;
}
int main()
{
    ios::sync_with_stdio(0);
    cin>>n>>m;
    init(n);
    for(int i=0;i<m;++i)
    {
        int u,v,k;
        cin>>u>>v>>k;
        color[k]=1;
        unite(u,v);
    }
    bool flag=1;
    int num=0;
    for(int i=0;i<3;++i)if(!color[i])flag=0;
    if(n<=3||m<3)flag=0;
    for(int i=0;i<n;++i)if(par[i]==i)num++;
    if(num>=2)flag=0;
    if(!flag)puts("no");
    else puts("yes");
    return 0;
}
