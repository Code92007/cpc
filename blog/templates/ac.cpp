template<int N>
struct AC{
    int tr[N][26],fail[N],q[N],cnt[N],tot;
    int node(){
        int u=tot++;
        memset(tr[u],0,sizeof tr[u]);
        fail[u]=0;
        return u;
    }
    void init(){
        tot=0;
        node();
    }
    int insert(const string &s){
        int u=0;
        for(char c:s){
            int &v=tr[u][c-'a'];
            if(!v)v=node();
            u=v;
        }
        return u;
    }
    void build(){
        int l=0,r=0;
        for(int &v:tr[0]){
            if(v)q[r++]=v;
        }
        while(l<r){
            int u=q[l++];
            for(int i=0;i<26;++i){
                int &v=tr[u][i],w=tr[fail[u]][i];
                if(v){
                    fail[v]=w;
                    q[r++]=v;
                }
                else v=w;
            }
        }
    }
    void run(const string &s){
        memset(cnt,0,tot*sizeof *cnt);
        int u=0;
        for(char c:s){
            u=tr[u][c-'a'];
            ++cnt[u];
        }
        for(int i=tot-2;i>=0;--i){
            int v=q[i];
            cnt[fail[v]]+=cnt[v];
        }
    }
};
