#include<bits/stdc++.h>
using namespace std;
const int N=1e3+10,M=N*N;
int n,m,a[N][N],b[M];
bool check(){
    random_shuffle(b+1,b+m+1);
    int c=0;
    for(int i=1;i<=n;++i){
        for(int j=1;j<=n;++j){
            a[i][j]=b[++c];
        }
    }
    unordered_map<int,bool>mp;
    auto add=[&](int x){
        if(mp.count(x))return false;
        mp[x]=true;
        return true;
    };
    int s3=0,s4=0;
    for(int i=1;i<=n;++i){
        int s=0,s2=0;
        s3+=a[i][i],s4+=a[i][n+1-i];
        for(int j=1;j<=n;++j){
            s+=a[i][j],s2+=a[j][i];
        }
        if(!add(s))return 0;
        if(!add(s2))return 0;
    }
    if(!add(s3))return 0;
    if(!add(s4))return 0;
    return 1;
}
int main(){
    scanf("%d",&n);
    m=n*n;
    for(int i=1;i<=m;++i){
        b[i]=i;
    }
    while(!check());
    for(int i=1;i<=n;++i){
        for(int j=1;j<=n;++j){
            printf("%d%c",a[i][j]," \n"[j==n]);
        }
    }
    return 0;
}
