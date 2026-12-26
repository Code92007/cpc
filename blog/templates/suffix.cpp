template<int N>
struct Suffix{
    int sa[N],rk[N],tmp[N],id[N],ht[N],cnt[N+256];
    void build(const string &s){
        int n=s.size(),m=256;
        for(int i=1;i<=n;++i){
            rk[i]=(unsigned char)s[i-1]+1;
            id[i]=i;
        }
        for(int k=1;n;k<<=1){
            memset(cnt,0,(m+1)*sizeof *cnt);
            for(int i=1;i<=n;++i){
                ++cnt[rk[i]];
            }
            for(int i=1;i<=m;++i){
                cnt[i]+=cnt[i-1];
            }
            for(int i=n;i>=1;--i){
                sa[cnt[rk[id[i]]]--]=id[i];
            }
            if(k>1){
                int w=k>>1;
                m=0;
                for(int i=1;i<=n;++i){
                    int x=sa[i],y=i>1?sa[i-1]:x;
                    int a=x+w<=n?rk[x+w]:0;
                    int b=y+w<=n?rk[y+w]:0;
                    if(i==1 || rk[x]!=rk[y] || a!=b)++m;
                    tmp[x]=m;
                }
                copy(tmp+1,tmp+n+1,rk+1);
                if(m==n)break;
            }
            int t=0;
            for(int i=n-k+1;i<=n;++i){
                id[++t]=i;
            }
            for(int i=1;i<=n;++i){
                if(sa[i]>k)id[++t]=sa[i]-k;
            }
        }
        for(int i=1,h=0;i<=n;++i){
            if(h)--h;
            if(rk[i]==1){
                ht[1]=h=0;
                continue;
            }
            int j=sa[rk[i]-1];
            while(i+h<=n && j+h<=n){
                if(s[i+h-1]!=s[j+h-1])break;
                ++h;
            }
            ht[rk[i]]=h;
        }
    }
};
