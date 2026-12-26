#include<bits/stdc++.h>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef double db;
typedef pair<int,int> P;
#define fi first
#define se second
#define pb push_back
#define dbg(x) cerr<<(#x)<<":"<<x<<" ";
#define dbg2(x) cerr<<(#x)<<":"<<x<<endl;
#define SZ(a) (int)(a.size())
#define sci(a) scanf("%d",&(a))
#define pt(a) printf("%d",a);
#define pte(a) printf("%d\n",a)
#define ptlle(a) printf("%lld\n",a)
#define debug(...) fprintf(stderr, __VA_ARGS__)
using namespace std;
const int N=505;
int n,d,a[N][N],b[N][N];
int main(){
    sci(n),sci(d);
    rep(i,1,n){
        rep(j,1,n){
            sci(a[i][j]);
        }
    }
    rep(k,0,1){
        int sum=0;
        rep(i,1,n){
            rep(j,1,n){
                int x=(i+j+k)%2,v=a[i][j]/d*d,v2;
                if(v<=a[i][j] && a[i][j]<=v+d)v2=v+d;
                else v2=v-d;
                b[i][j]=((v/d+x)%2==0?v:v2);
                sum+=abs(b[i][j]-a[i][j]);
            }
        }
        if(sum<=n*n*d/2){
            rep(i,1,n){
                rep(j,1,n){
                    printf("%d%c",b[i][j]," \n"[j==n]);
                }
            }
            return 0;
        }
    }
    assert(false);
    return 0;
}
