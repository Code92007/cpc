template<int N>
struct Trie{
    int tr[N][2],cnt[N],tot;
    int node(){
        int x=tot++;
        tr[x][0]=tr[x][1]=cnt[x]=0;
        return x;
    }
    void init(){
        tot=0;
        node();
    }
    void add(int x,int v=1){
        int u=0;
        for(int i=30;i>=0;--i){
            int j=x>>i&1;
            if(!tr[u][j])tr[u][j]=node();
            u=tr[u][j];
            cnt[u]+=v;
        }
    }
    int query(int x){
        int u=0,ans=0;
        for(int i=30;i>=0;--i){
            int j=(x>>i&1)^1;
            int v=tr[u][j];
            if(v && cnt[v]){
                ans|=1<<i;
                u=v;
            }
            else u=tr[u][j^1];
        }
        return ans;
    }
};
