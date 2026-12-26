namespace Poly{
    typedef unsigned long long ull;
    typedef vector<int> poly;
    const int N=1<<19,mod=998244353;
    int w[N];
    ull F[N];
    int modpow(int x,int n,int mod){
        int res=1;
        for(;n;x=1ll*x*x%mod,n>>=1)
            if(n&1)res=1ll*res*x%mod;
        return res;
    }
    void Init(){
        if(w[1])return;
        for(int i=1;i<N;i<<=1){
            w[i]=1;
            int t=modpow(3,(mod-1)/i/2,mod);
            for(int j=1;j<i;++j){
                w[i+j]=1ll*w[i+j-1]*t%mod;
            }
        }
    }
    void DFT(poly &f,int n){
        Init();
        f.resize(n);
        for(int i=0,j=0;i<n;++i){
            F[i]=f[j];
            for(int k=n>>1;(j^=k)<k;k>>=1){
            }
        }
        for(int i=1;i<n;i<<=1){
            for(int j=0;j<n;j+=i<<1){
                ull *a=F+j,*b=a+i;
                if(i<4){
                    for(int k=0;k<i;++k){
                        int t=b[k]*w[i+k]%mod;
                        b[k]=(a[k]+mod-t)%mod;
                        a[k]=(a[k]+t)%mod;
                    }
                    continue;
                }
                for(int k=0;k<i;k+=4,a+=4,b+=4){
                    int *p=w+i+k;
                    int x=p[0]*b[0]%mod,y=p[1]*b[1]%mod;
                    int u=p[2]*b[2]%mod,v=p[3]*b[3]%mod;
                    b[0]=a[0]+mod-x;a[0]+=x;
                    b[1]=a[1]+mod-y;a[1]+=y;
                    b[2]=a[2]+mod-u;a[2]+=u;
                    b[3]=a[3]+mod-v;a[3]+=v;
                }
            }
        }
        for(int i=0;i<n;++i){
            f[i]=F[i]%mod;
        }
    }
    void IDFT(poly &f,int n){
        f.resize(n);
        reverse(f.begin()+1,f.end());
        DFT(f,n);
        int v=modpow(n,mod-2,mod);
        for(int &x:f){
            x=1ll*x*v%mod;
        }
    }
    poly mul(poly a,poly b){
        if(a.empty() || b.empty())return {};
        int len=a.size()+b.size()-1,n=1;
        if(len>N)throw length_error("NTT");
        while(n<len){
            n<<=1;
        }
        DFT(a,n);
        DFT(b,n);
        for(int i=0;i<n;++i){
            a[i]=1ll*a[i]*b[i]%mod;
        }
        IDFT(a,n);
        a.resize(len);
        return a;
    }
}
