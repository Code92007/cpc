template<int N,int mod>
struct Matrix{
    int a[N][N];
    Matrix(){
        memset(a,0,sizeof a);
    }
    Matrix operator*(const Matrix &b)const{
        Matrix c;
        for(int i=0;i<N;++i){
            for(int k=0;k<N;++k){
                if(!a[i][k])continue;
                for(int j=0;j<N;++j){
                    ll v=1ll*a[i][k]*b.a[k][j];
                    c.a[i][j]=(c.a[i][j]+v)%mod;
                }
            }
        }
        return c;
    }
    Matrix power(ll n)const{
        Matrix x=*this,res;
        for(int i=0;i<N;++i){
            res.a[i][i]=1;
        }
        for(;n;n>>=1){
            if(n&1)res=res*x;
            x=x*x;
        }
        return res;
    }
};
