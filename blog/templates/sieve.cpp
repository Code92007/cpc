template<int N>
struct Sieve{
    int pr[N],phi[N],mu[N],cnt;
    void init(int n){
        cnt=0;
        memset(phi,0,(n+1)*sizeof *phi);
        phi[1]=mu[1]=1;
        for(int i=2;i<=n;++i){
            if(!phi[i]){
                pr[cnt++]=i;
                phi[i]=i-1,mu[i]=-1;
            }
            for(int j=0;j<cnt && pr[j]<=n/i;++j){
                int p=pr[j],x=i*p;
                if(i%p==0){
                    phi[x]=phi[i]*p;
                    mu[x]=0;
                    break;
                }
                phi[x]=phi[i]*(p-1);
                mu[x]=-mu[i];
            }
        }
    }
};
