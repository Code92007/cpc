### 题目

![原文配图](https://pic1.zhimg.com/v2-22ccac6bd4041716ebe97ce0f88f51e5_r.jpg?source=d16d100b)

像麻将一样，可以打三个相同的，也可以打顺子，

问多少个区间恰好能打完，sumn不超过1e5，ai<=8

### 思路来源

乱搞ac

### 题解

用的香港站群里的链接抢先补了个学弟没过的题，如果下周打ucup的话可以关了

其实是个原，但是是五年前的原，

[Codeforces Global Round 1 D - Jongmah(dp)](https://blog.csdn.net/Code92007/article/details/86776899)

不过原的地方也就是这个性质，

注意到如果有xxxyyyzzz存在的话，打三个顺子和打三个相同是等价的，

所以以某个开头的顺子数只会小于3，即0、1、2

那么只有{1,2,3}{2,3,4}{3,4,5}{4,5,6}{5,6,7}{6,7,8}这六种顺子，

3^6枚举每个顺子剩了几个，从而确定每张牌至少需要几个，

当前扫到r，用这8张牌的限制确定一个对应的l，

前缀和作差时的左端点需要小于等于l，和对应需要的状态state，

8张牌的state每个是可以对3取模的，对应了多余的部分可以3个3个打掉

扫一遍把每个r对应的询问(l,state)离线下来，再扫一遍把(l,state)各询问回答上即可

### 代码

```cpp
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
const int N=1e5+10,M=3,K=7e3+10;//3^6
int t,n,a[N],dp[K],lim[10],pw[10],step[10],cnt[10],now[K];
vector<int>pos[10],ask[N];
void dfs(int x,int mn,int chs){
	//printf("x:%d mn:%d chs:%d\n",x,mn,chs);
	if(x==7){
		lim[7]=step[5]+step[6];
		lim[8]=step[6];
		int nhs=chs;
		rep(y,7,8){
			if(SZ(pos[y])<lim[y])return;
			if(lim[y]){
				int sz=SZ(pos[y]);
				mn=min(mn,pos[y][sz-lim[y]]-1);
				int cur=(nhs%pw[y+1])/pw[y];
				int nex=((cur-lim[y])%3+3)%3;
				nhs-=cur*pw[y];
				nhs+=nex*pw[y];
			}
		}
		//printf("mn:%d nhs:%d\n",mn,nhs);
		ask[mn].pb(nhs);
		return;
	}
	rep(i,0,2){
		step[x]=i;
		lim[x]=step[x];
		if(x>1)lim[x]+=step[x-1];
		if(x>2)lim[x]+=step[x-2];
		//printf("x:%d i:%d lim:%d\n",x,i,lim[x]);
		if(SZ(pos[x])<lim[x])break;
		//printf("x2:%d i:%d lim:%d sz:%d\n",x,i,lim[x],SZ(pos[x]));
		int nhs=chs;
		if(lim[x]){
			int sz=SZ(pos[x]);
			mn=min(mn,pos[x][sz-lim[x]]-1);
			int cur=(nhs%pw[x+1])/pw[x];
			int nex=((cur-lim[x])%3+3)%3;
			//printf("x:%d i:%d cur:%d nex:%d lim:%d\n",x,i,cur,nex,lim[x]);
			nhs-=cur*pw[x];
			nhs+=nex*pw[x];
		}
		dfs(x+1,mn,nhs);
	}
}
void sol(){
	sci(n);
	memset(dp,0,sizeof dp);
	memset(cnt,0,sizeof cnt);
	memset(now,0,sizeof now);
	int hs=0;
	rep(i,1,n){
		sci(a[i]);
		cnt[a[i]]++;
		cnt[a[i]]%=3;
		if(!cnt[a[i]])hs-=2*pw[a[i]];
		else hs+=pw[a[i]];
		//printf("i:%d hs:%d\n",i,hs);
		pos[a[i]].pb(i);
		dfs(1,i-1,hs);
	}
	memset(now,0,sizeof now);
	memset(cnt,0,sizeof cnt);
	hs=0;
	now[0]=1;
	ll ans=0;
	rep(i,0,n){
		if(i){
			cnt[a[i]]++;
			cnt[a[i]]%=3;
			if(!cnt[a[i]])hs-=2*pw[a[i]];
			else hs+=pw[a[i]];
			now[hs]++;
		}
		for(auto &x:ask[i]){
			ans+=now[x];
		}
		ask[i].clear();
	}
	printf("%lld\n",ans);
	rep(i,1,8){
		pos[i].clear();
	}
}
int main(){
	pw[1]=1;
	rep(i,2,9)pw[i]=pw[i-1]*3;
	sci(t); // t=1
	while(t--){
		sol();
	}
	return 0;
}
```

---

作者 孤注一智 · [知乎 原文](https://zhuanlan.zhihu.com/p/14071203364)
