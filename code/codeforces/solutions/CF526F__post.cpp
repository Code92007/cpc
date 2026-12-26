#include<bits/stdc++.h>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
typedef long long ll;
typedef double db;
typedef pair<ll,int> P;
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
using namespace std;
const int N=3e5+10,M=2*N;
typedef long long ll;
int n,a[N],now[M];
ll ans;
struct node{
	int a,b,c;
	bool operator<(const node &x){
		return a<x.a||(a==x.a&&b<x.b)||(a==x.a&&b==x.b&&c<x.c);
	}
	bool operator==(const node &x){
		return a==x.a&&b==x.b&&c==x.c;
	}
}e[N];
void cdq(int l,int r){
	if(l==r)return;
	int m=(l+r)/2;
	cdq(l,m);
	cdq(m+1,r);
	//printf("l:%d r:%d\n",l,r);
	int mn=n,mx=1;
	per(i,m,l){
		mn=min(mn,a[i]);
		mx=max(mx,a[i]);
		e[i]={i,mn,mx};//1 3 4 5 6 10 a b c d a<=b<=c<=d 2*b<=d 2*a<=c
	}
	mn=n,mx=1;
	rep(i,m+1,r){
		mn=min(mn,a[i]);
		mx=max(mx,a[i]);
		e[i]={i,mn,mx};
	}
    //有单调性
	//1.mn来自左侧,mx来自右侧,mxr-mnl=r-l,mxr-r=mnl-l
    {
        int h=m+1,t=m;
        per(i,m,l){
            while(t+1<=r && e[t+1].b>=e[i].b){
                int w=e[t+1].c-e[t+1].a+n;
                now[w]++;
                t++;
            }
            while(h<=t && e[h].c<=e[i].c){
                int w=e[h].c-e[h].a+n;
                now[w]--;
                h++;
            }
            int w2=e[i].b-e[i].a+n;
            ans+=now[w2];
        }
        while(h<=t){
            int w=e[h].c-e[h].a+n;
            now[w]--;
            h++;
        }
    }
	//2.mn来自左侧,mx来自左侧,mxl-mnl=r-l,mxl-mnl+l=r
    {
        int h=m+1,t=m;
        per(i,m,l){
            while(t+1<=r && e[t+1].b>=e[i].b && e[t+1].c<=e[i].c){
                int w=e[t+1].a;
                now[w]++;
                t++;
            }
            int w2=e[i].c-e[i].b+e[i].a;
            if(1<=w2 && w2<=n)ans+=now[w2];
        }
        while(h<=t){
            int w=e[h].a;
            now[w]--;
            h++;
        }
    }
    //3.mn来自右侧,mx来自左侧,mxl-mnr=r-l,mxl+l=mnr+r
    {
        int h=m,t=m+1;
        rep(i,m+1,r){
            while(t-1>=l && e[t-1].b>=e[i].b){
                int w=e[t-1].c+e[t-1].a;
                now[w]++;
                t--;
            }
            while(h>=t && e[h].c<=e[i].c){
                int w=e[h].c+e[h].a;
                now[w]--;
                h--;
            }
            int w2=e[i].b+e[i].a;
            ans+=now[w2];
        }
        while(h>=t){
            int w=e[h].c+e[h].a;
            now[w]--;
            h--;
        }
    }
    //4.mn来自右侧,mx来自右侧,mxr-mnr=r-l,l=r+mnr-mxr
    {
        int h=m,t=m+1;
        rep(i,m+1,r){
            while(t-1>=l && e[t-1].b>=e[i].b && e[t-1].c<=e[i].c){
                int w=e[t-1].a;
                now[w]++;
                t--;
            }
            int w2=e[i].a+e[i].b-e[i].c;
            if(1<=w2 && w2<=n)ans+=now[w2];
        }
        while(h>=t){
            int w=e[h].a;
            now[w]--;
            h--;
        }
    }
}

int main(){
	sci(n);
	rep(i,1,n){
		int x,y;
		scanf("%d%d",&x,&y);
		a[x]=y;
	}
	cdq(1,n);
	//reverse(a+1,a+n+1);
	//cdq(1,n);
	printf("%lld\n",ans+n);
	return 0;
}
