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
const int N=105;
int t,n,col[N];
vector<int>e[N];
int mp[N][N];
char s[10];
void clr(int x){
    if(x<0)return;
    e[x].clear();
}
void add(int x,int y){
    if(x<0)return;
    e[x].pb(y);
}
bool ask(int i,int j){
    if(i>j)return 0;
    if(~mp[i][j])return mp[i][j];
    printf("? %d %d\n",i,j);
    fflush(stdout);
    scanf("%s",s);
    return mp[i][j]=(strcmp(s,"YES")==0);
}
void out(){
    printf("! ");
    rep(i,1,n){
        printf("%d%c",col[i]," \n"[i==n]);
    }
    fflush(stdout);
}
int main(){
    sci(t);
    while(t--){
        memset(col,0,sizeof col);
        memset(mp,-1,sizeof mp);
        sci(n);
        rep(i,1,n)e[i].clear();
        int f=n,s=-1,las=-1,f1=-1,f2=-1;
        bool x,y;
        per(i,n-1,1){
            x=ask(i,f),y=ask(i,s);
            if(x && y){
                add(f,i);
                add(s,i);
                las=i,f1=f,f2=s;
                f=i,s=-1;
            }
            else if(x){
                add(f,i);
                f=i;
            }
            else if(y){
                add(s,i);
                s=i;
            }
            else{
                if(las==-1)s=i;
                else{
                    y=ask(i,las);
                    if(y){add(las,i);s=i;continue;}
                    y=ask(i,f1);
                    if(y){clr(f1);add(f1,i);s=i;}
                    else{clr(f2);add(f2,i);s=i;}
                }
            }
        }
        for(int i=n;;i=e[i][0]){
            col[i]=1;
            if(e[i].empty())break;
        }
        out();
    }
    return 0;
}
