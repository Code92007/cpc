template<int N>
struct RMQ{
    static const int K=32-__builtin_clz(N);
    int f[K][N];
    void init(int *a,int n){
        for(int i=1;i<=n;++i){
            f[0][i]=a[i];
        }
        for(int j=1;(1<<j)<=n;++j){
            int k=1<<(j-1);
            for(int i=1;i+2*k-1<=n;++i){
                f[j][i]=min(f[j-1][i],f[j-1][i+k]);
            }
        }
    }
    int query(int l,int r){
        int j=31-__builtin_clz(r-l+1);
        return min(f[j][l],f[j][r-(1<<j)+1]);
    }
};
