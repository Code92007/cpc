#include<bits/stdc++.h>
using namespace std;
const int N=2e5+10;
int T,n,a[N],b[N],p[N],c[N];
int col[N],w[N],q1[N],q0[N];
int sol(){
    if(equal(a+1,a+n+1,b+1))return 0;
    if(b[1]>b[2]){
        for(int i=1;i<=n;++i){
            a[i]=n+1-a[i];
            b[i]=n+1-b[i];
        }
    }
    int k=1;
    while(k<n && b[k]<b[k+1]){
        ++k;
    }
    for(int i=k;i<n;++i){
        if(b[i]<b[i+1])return -1;
    }
    for(int i=1;i<=n;++i){
        p[a[i]]=i;
        c[b[i]]=(i<k);
    }
    int m=0;
    for(int i=1;i<n;++i){
        if(i==1 || c[i]!=c[i-1]){
            col[++m]=c[i];
            w[m]=p[i];
        }
        else if(c[i])w[m]=max(w[m],p[i]);
        else w[m]=min(w[m],p[i]);
    }
    int h1=1,t1=0,h0=1,t0=0,l=1,ans=0;
    for(int r=1;r<=m;++r){
        if(col[r]){
            while(h1<=t1 && w[q1[t1]]<=w[r]){
                --t1;
            }
            q1[++t1]=r;
        }
        else{
            while(h0<=t0 && w[q0[t0]]>=w[r]){
                --t0;
            }
            q0[++t0]=r;
        }
        while(h1<=t1 && h0<=t0 && w[q1[h1]]>w[q0[h0]]){
            if(q1[h1]==l)++h1;
            if(q0[h0]==l)++h0;
            ++l;
        }
        ans=max(ans,r-l+1);
    }
    return m-ans+1;
}
int main(){
    scanf("%d",&T);
    while(T--){
        scanf("%d",&n);
        for(int i=1;i<=n;++i){
            scanf("%d",&a[i]);
        }
        for(int i=1;i<=n;++i){
            scanf("%d",&b[i]);
        }
        printf("%d\n",sol());
    }
}
