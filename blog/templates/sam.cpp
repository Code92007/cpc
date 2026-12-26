template<int N>
struct SAM{
    struct node{
        int tr[26],fa,len;
    }e[N];
    int tot,last;
    void init(){
        tot=last=1;
        memset(e,0,2*sizeof *e);
    }
    void add(char c){
        int i=c-'a',p=last,u=++tot;
        memset(&e[u],0,sizeof e[u]);
        e[u].len=e[p].len+1;
        last=u;
        while(p && !e[p].tr[i]){
            e[p].tr[i]=u;
            p=e[p].fa;
        }
        if(!p){
            e[u].fa=1;
            return;
        }
        int v=e[p].tr[i];
        if(e[v].len==e[p].len+1){
            e[u].fa=v;
            return;
        }
        int w=++tot;
        e[w]=e[v];
        e[w].len=e[p].len+1;
        e[u].fa=e[v].fa=w;
        while(p && e[p].tr[i]==v){
            e[p].tr[i]=w;
            p=e[p].fa;
        }
    }
    ll count(){
        ll ans=0;
        for(int i=2;i<=tot;++i){
            ans+=e[i].len-e[e[i].fa].len;
        }
        return ans;
    }
};
