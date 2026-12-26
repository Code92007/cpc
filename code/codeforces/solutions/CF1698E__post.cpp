#include<iostream>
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
#define scll(a) scanf("%lld",&(a))
#define pt(a) printf("%d",a);
#define pte(a) printf("%d\n",a)
#define ptlle(a) printf("%lld\n",a)
#define debug(...) fprintf(stderr, __VA_ARGS__)
const int N=2e5+10,mod=998244353;
int t,n,s,a[N],b[N],posa[N],posb[N];
bool vis[N];
/*
原序列
n=7 s=4
a: 1 3 6 2 7 4 5
b: 2 5 1 -1 -1 4 -1
转化序列
posa: 1 4 2 6 7 3 5
posb: -1 1 -1 6 2 -1 -1
其中4 7 3 5是可用的-1位置，第一个位置只能用到[1 4 2 6 7]里的可用位置
对于posb的每一个为-1的位置i，只有posa中[1,min(i+s,n)]中，那些值没有在posb中出现过的位置是可取的，记这个值的个数为cnt，则对于每个posb的-1位置，ans*=cnt,cnt-=1
*/
int sol(){
    sci(n),sci(s);
    rep(i,1,n){
        sci(a[i]);
        posa[a[i]]=i;
        posb[i]=-1;
        vis[i]=0;
    }
    rep(i,1,n){
        sci(b[i]);
        if(b[i]==-1)continue;
        posb[b[i]]=i;
        vis[i]=1;
    }
    rep(i,1,n){
        if(b[i]==-1)continue;
        //printf("i:%d a:%d b:%d\n",i,a[i],b[i]);
        if(a[i]-b[i]>s)return 0; //若b[i]需要被归位，且当前占住i位置的值a[i]>b[i]+s，说明增序考虑到i时，a[i]是挪不走的，无解
    }
    int cur=0,ans=1,cnt=0;
    rep(i,1,n){
        while(cur+1<=min(n,i+s)){
            cur++;
            cnt+=(!vis[posa[cur]]);
        }
        //printf("i:%d cur:%d cnt:%d\n",i,cur,cnt);
        if(posb[i]==-1){
            ans=1ll*ans*cnt%mod;
            cnt--;
        }
    }
    return ans;
}
int main(){
    sci(t);
    while(t--){
        pte(sol());
    }
	return 0;
}
