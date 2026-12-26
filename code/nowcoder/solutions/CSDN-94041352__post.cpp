#include<bits/stdc++.h>
using namespace std;
const int mod=1e9+7;
typedef long long ll;
const int N=1e5+10;
int t,n,m;
ll a[N],b[N],c[N];
int op,pos;
void pre(ll p[],int len)
{
    for(int i=1;i<=len;++i)
    p[i]=(p[i]+p[i-1])%mod;
}
int main()
{
    scanf("%d",&t);
    while(t--)
    {
        scanf("%d%d",&n,&m);
        for(int i=1;i<=n;++i)
        a[i]=b[i]=c[i]=0;
        for(int i=1;i<=m;++i)
        {
            scanf("%d%d",&op,&pos);
            if(op==1)a[pos]++;
            else if(op==2)b[pos]++;
            else if(op==3)c[pos]++,c[pos+1]++;
        }
        pre(a,n);
        pre(b,n);pre(b,n);
        pre(c,n);pre(c,n);pre(c,n);
        for(int i=1;i<=n;++i)
            printf("%lld%c",(a[i]+b[i]+c[i])%mod,i==n?'\n':' ');
    }
    return 0;
}
