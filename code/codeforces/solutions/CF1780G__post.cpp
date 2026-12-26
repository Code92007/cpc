#include<iostream>
#include<vector>
#include<cstring>
#include<algorithm>
using namespace std;
struct SAM{
    static const int N=1e6+10;
    struct NODE{
        int ch[26]; // 每个节点添加一个字符后到达的节点
        int len;  // 每个节点代表的状态中的最大串长
        int fa; // 每个节点在parent树上的父亲节点, 即该节点link边指向的节点
        int sz; //
        NODE(){memset(ch,0,sizeof(ch));len=0;}
    }dian[N<<1]; // 节点数开串长的两倍
    int n; // 串长
    char s[N]; // 串
    int las=1; // las: 上一个用到的节点编号
    int tot=1; // tot: 当前用到的节点编号
    // 向SAM中插入一个字符c
    void add(int c){
        int p=las; // 上一个状态的节点
        int np=las=++tot; // 要加入的状态的节点
        dian[np].sz=1; // 叶子节点endpos大小为1
        dian[np].len=dian[p].len+1; // 新状态比上一个装填多一个首字符
        for(;p&&!dian[p].ch[c];p=dian[p].fa)dian[p].ch[c]=np; // 指针p沿link边回跳,直至找到一个节点包含字符c的出边，无字符c的出边则将出边指向新状态的节点
        if(!p)dian[np].fa=1;// 以上为case 1，指针p到SAM的起点的路径上的节点都无字符c的出边，将新节点作为SAM的起点的一个儿子节点
        else{ // 节点p包含字符c的出边
            int q=dian[p].ch[c]; // 节点p的字符c的出边指向的节点
            if(dian[q].len==dian[p].len+1)dian[np].fa=q;// 以上为case 2，节点p和q代表的状态的最大串长相差1
            else{ // 节点p和q代表的状态的最大串长相差>1
                int nq=++tot; // 新建一个节点nq
                dian[nq]=dian[q]; // 节点nq克隆节点q的信息
                dian[nq].sz=0; // nq产生时，是一个分支节点，需要从后续儿子节点里更新获取sz
                dian[nq].len=dian[p].len+1; // 保证节点p和nq代表的状态的最大串长相差1
                dian[q].fa=dian[np].fa=nq;
                for(;p&&dian[p].ch[c]==q;p=dian[p].fa)dian[p].ch[c]=nq;// 以上为case 3，将节点p到SAM的起点的路径上的所有节点的字符c的出边指向的节点替换为nq
            }
        }
    }

    vector<int>fac[N];
    void get_fac(){
        for(int i=1;i<N;++i){
            for(int j=i;j<N;j+=i){
                fac[j].push_back(i);
            }
        }
    }
    // 统计<=x的d的约数的个数
    int cal(int d,int x){
        return upper_bound(fac[d].begin(),fac[d].end(),x)-fac[d].begin();
    }

    void init(){
        scanf("%d%s",&n,s);
        for(int i=0;i<n;i++)add(s[i]-'a');
    }
    int b[N<<1],a[N<<1]; // b: 用于基数排序 a: 用于记录点号
    // 按长度基数排序，短的在前长的在后
    // 另一种方法是用vector直接建出parent树，对parent树直接dfs
    void base_sort(){
        for(int i=1;i<=tot;++i)b[dian[i].len]++;
        for(int i=1;i<=tot;++i)b[i]+=b[i-1];
        for(int i=1;i<=tot;++i)a[b[dian[i].len]--]=i;
    }
    // 逆拓扑序遍历求出sz，每个节点串长（dian[fa].len,dian[u].len]，出现次数dian[u].sz，统计dian[u].sz的因数
    void get_sz(){
        long long ans=0;
        for(int i=tot;i>=1;--i){
            int u=a[i],fa=dian[u].fa;
            dian[fa].sz+=dian[u].sz;
            //cout<<"u:"<<u<<" sz:"<<dian[u].sz<<" len:"<<dian[u].len<<" falen:"<<dian[fa].len<<" cnt:"<<cal(dian[u].sz,dian[u].len)-cal(dian[u].sz,dian[fa].len)<<endl;
            ans+=1ll*dian[u].sz*(cal(dian[u].sz,dian[u].len)-cal(dian[u].sz,dian[fa].len));
        }
        cout<<ans<<endl;
    }
    void solve(){
        init();
        get_fac();
        base_sort();
        get_sz();
    }
}sam;
int main(){
    sam.solve();
    return 0;
}
