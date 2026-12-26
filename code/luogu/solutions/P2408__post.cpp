#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
typedef long long ll;
struct SAM{
    struct NODE
    {
        int ch[26];
        int len,fa,sz;
        NODE(){memset(ch,0,sizeof(ch));len=sz=0;}
    }dian[N<<1];
    int las=1,tot=1,len;//rt为1 代表空串
    char s[N];
    void add(int c)
    {
        int p=las;int np=las=++tot;
        dian[np].sz=1;
        dian[np].len=dian[p].len+1;
        for(;p&&!dian[p].ch[c];p=dian[p].fa)dian[p].ch[c]=np;
        if(!p)dian[np].fa=1;//以上为case 1
        else
        {
            int q=dian[p].ch[c];
            if(dian[q].len==dian[p].len+1)dian[np].fa=q;//以上为case 2
            else
            {
                int nq=++tot;dian[nq]=dian[q];
                dian[nq].sz=0;
                dian[nq].len=dian[p].len+1;
                dian[q].fa=dian[np].fa=nq;
                for(;p&&dian[p].ch[c]==q;p=dian[p].fa)dian[p].ch[c]=nq;//以上为case 3
            }
        }
    }
    void init()
    {
        scanf("%d%s",&len,s);
        for(int i=0;i<len;i++)add(s[i]-'a');
    }
}sam;
int c[N<<1],a[N<<1];//c用于基数排序 a用于记录点号
ll ans[N<<1];
int main()
{
    sam.init();
    for(int i=1;i<=sam.tot;++i)c[sam.dian[i].len]++;
    for(int i=1;i<=sam.tot;++i)c[i]+=c[i-1];
    for(int i=1;i<=sam.tot;++i)a[c[sam.dian[i].len]--]=i;
    for(int i=sam.tot;i>=1;--i){//从DAG拓扑序底层开始考虑其后继 逆拓扑序
        int now=a[i];
        for(int j=0;j<26;++j){
            int nex=sam.dian[now].ch[j];
            if(nex){
                ans[now]+=ans[nex]+1;
            }
        }
    }
    printf("%lld\n",ans[1]);
    return 0;
}
