#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
#define pb push_back
const int N=20,M=1<<20;
ll dp[M][N],can[M],ans;//dp[i][j]表示当前从lowbit(i)出发，访问了i内的点，且到达j的简单路径数
P pre[M][N];
int n,m,u,v,all,res[N];
vector<int>e[N];
int main(){
	memset(res,-1,sizeof res);
    scanf("%d%d",&n,&m);
    for(int i=0;i<n;++i){
    	can[1<<i]|=(1<<i);
    }
    for(int i=1;i<=m;++i){
        scanf("%d%d",&u,&v);
        u--;v--;
        can[1<<u]|=(1<<v);
        can[1<<v]|=(1<<u);
        e[u].pb(v);e[v].pb(u);
    }
    for(int i=0;i<n;++i){
        dp[1<<i][i]=1;
    }
    int up=1<<n;
    for(int i=1;i<up;++i){
    	for(int j=0;j<n;++j){
    		if(i>>j&1){
    			can[i]=can[i^(1<<j)]|can[1<<j];
    			break;
    		}
    	}
    }
    for(int i=1;i<up;++i){
        for(int j=0;j<n;++j){
            if(!dp[i][j])continue;
            for(int k=0;k<e[j].size();++k){
                int v=e[j][k];
                if((i&(-i))>(1<<v))continue;
                if(i&(1<<v)){
                    if((i&(-i))==(1<<v)){
                        if(can[i]==up-1){
                        	//printf("i:%d j:%d\n",i,j);
                        	puts("Yes");
                        	//printf("v:%d j:%d\n",v,j);
                        	res[v]=j;
                        	for(int x=i,y=j,px,py;x;x=px,y=py){
                        		px=pre[x][y].first,py=pre[x][y].second;
                        		if(!px)break;
                        		res[y]=py;
                        		//printf("x:%d y:%d px:%d py:%d\n",x,y,px,py);
                        	}
                        	for(int l=0;l<n;++l){
                        		if(res[l]==-1){
                        			for(auto &v:e[l]){
                        				if(i&(1<<v)){
                        					res[l]=v;
                        					break;
                        				}
                        			}
                        		}
                        	}
                        	for(int l=0;l<n;++l){
                        		printf("%d%c",res[l]+1," \n"[l==n-1]);
                        	}
                        	return 0;
                        }
                    }
                }
                else{
                    dp[i|(1<<v)][v]+=dp[i][j];
                    pre[i|(1<<v)][v]=P(i,j);
                }
            }
        }
    }
    puts("No");
    return 0;
}
