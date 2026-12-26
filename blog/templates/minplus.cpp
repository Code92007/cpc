template<int N>
struct MinPlus{
    static constexpr ll INF=0x3f3f3f3f3f3f3f3fll;
    ll a[N][N];
    MinPlus(bool unit=false){
        memset(a,(int)INF,sizeof a);
        if(unit){
            for(int i=0;i<N;++i){
                a[i][i]=0;
            }
        }
    }
    MinPlus operator*(const MinPlus &b)const{
        MinPlus c;
        for(int i=0;i<N;++i){
            for(int k=0;k<N;++k){
                if(a[i][k]==INF)continue;
                for(int j=0;j<N;++j){
                    if(b.a[k][j]==INF)continue;
                    ll v=a[i][k]+b.a[k][j];
                    c.a[i][j]=min(c.a[i][j],v);
                }
            }
        }
        return c;
    }
};
