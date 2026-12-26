#include<bits/stdc++.h>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
#define sci(a) scanf("%d",&(a))
#define pb push_back
#define SZ(x) (int)(x.size())
const int N=510;
typedef vector<int> vec;
typedef vector<vec> mat;
mat a(3,vec(3));
int n;
mat dfs(int n){
    if(n==3){
        return a;
    }
    mat b=dfs(n-1),c(n,vec(n));
    //让b矩阵当c矩阵的右上角 且保持值最大
    rep(i,0,n-2){
        rep(j,1,n-1){
            c[i][j]=b[i][j-1]+2*n-1;
        }
    }
    int t=0;
    if(n%2==0){
        per(i,n-1,0){
            c[n-1][i]=++t;
        }
        per(i,n-2,0){
            c[i][0]=++t;
        }
    }
    else{
        rep(i,0,n-1){
            c[i][0]=++t;
        }
        rep(i,1,n-1){
            c[n-1][i]=++t;
        }
    }
    return c;
}
int main(){
    a[0][0]=1;a[0][1]=4;a[0][2]=5;
    a[1][0]=7;a[1][1]=6;a[1][2]=9;
    a[2][0]=8;a[2][1]=3;a[2][2]=2;
    sci(n);
    if(n<3){
        puts("-1");
    }
    else{
        mat ans=dfs(n);
        rep(i,0,n-1){
            rep(j,0,n-1){
                printf("%d%c",ans[i][j]," \n"[j==n-1]);
            }
        }
    }
	return 0;
}
