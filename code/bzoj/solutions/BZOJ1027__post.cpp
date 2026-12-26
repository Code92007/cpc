#include <cstdio>
#include <cstring>
#include <iostream>
#include <algorithm>
#include <cmath>
#include <vector>
#include <deque>
#include <queue>
using namespace std;

typedef double db;

const db EPS = 1e-8;
const int N=505,INF=0x3f3f3f3f;

inline int sign(db a) {
	return a < -EPS ? -1 : a > EPS;
}

inline int cmp(db a, db b){//精度比较函数
	return sign(a-b);
}

struct P {//点
	db x, y;
	P() {}
	P(db _x, db _y) : x(_x), y(_y) {}
	P operator+(P p) { return P(x + p.x, y + p.y); }
	P operator-(P p) { return P(x - p.x, y - p.y); }
	P operator*(db d) { return P(x * d, y * d); }
	P operator/(db d) { return P(x / d, y / d); }
	bool operator<(P p) const {
		int c = cmp(x, p.x);
		if (c) return c == -1;
		return cmp(y, p.y) == -1;
	}
	db dot(P p) { return x * p.x + y * p.y; }//点积
	db det(P p) { return x * p.y - y * p.x; }//叉积
}e[N],f[N];

#define cross(p1,p2,p3) ((p2.x-p1.x)*(p3.y-p1.y)-(p3.x-p1.x)*(p2.y-p1.y))
#define crossOp(p1,p2,p3) sign(cross(p1,p2,p3))

int m,n,dp[N][N];
db z;

int main(){
	int i,j,k;
	scanf("%d%d",&m,&n);
	for(i=1;i<=m;++i){//给出的点集
		scanf("%lf%lf%lf",&e[i].x,&e[i].y,&z);
	}
	for(i=1;i<=n;++i){//必包含在内的点集
		scanf("%lf%lf%lf",&f[i].x,&f[i].y,&z);
	}
	//m个点内选出最少的点集S 使S构成的闭包包含n个点构成的闭包
	memset(dp,INF,sizeof dp);
	for(i=1;i<=m;++i){
		for(j=1;j<=m;++j){
			bool ok=1;
			for(k=1;k<=n;++k){
				int sg=sign(crossOp(e[i],f[k],e[j]));
				if(sg<0)continue;
				P g=f[k]-e[i];
				if(sg==0 && sign(g.dot(f[k]-e[j]))<=0)continue;//k位于向量i->j左侧 或位于线段ij上
				ok=0;
				break;//不加会TLE
			}
			if(ok)dp[i][j]=1;
		}
	}
	for(k=1;k<=m;++k){
		for(i=1;i<=m;++i){
			if(dp[i][k]==INF)continue;//不加会TLE
			for(j=1;j<=m;++j){
				dp[i][j]=min(dp[i][k]+dp[k][j],dp[i][j]);
			}
		}
	}
	int ans=INF;
	for(i=1;i<=m;++i){
		ans=min(ans,dp[i][i]);
	}
	if(ans==INF)ans=-1;
	printf("%d\n",ans);
	return 0;
}
