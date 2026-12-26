#include<bits/stdc++.h>
using namespace std;
const int N=1e6+10,off=2,INF=0x3f3f3f3f;
char s[N];
int n,dp[2][2*off+1][2*off+1];
int main(){
    scanf("%d",&n);
    assert(2<=n && n<=1000000);
    scanf("%s",s);
    for(int i=0;i<n;++i){
        assert('a'<=s[i] && s[i]<='z');
    }
    memset(dp,INF,sizeof dp);
    int v=s[0]-'a',w=s[1]-'a';
    for(int i=-off;i<=off;++i){
    	//if(v+i<0 || v+i>=26)continue;
    	for(int j=-off;j<=off;++j){
    		//if(w+j<0 || w+j>=26)continue;
    		if((v+i+26)%26==(w+j+26)%26)continue;
    		dp[1][i+off][j+off]=min(dp[1][i+off][j+off],abs(i)+abs(j));
    	}
    }
    for(int l=2;l<n;++l){
    	int v=s[l-2]-'a',w=s[l-1]-'a',u=s[l]-'a';
        memset(dp[l&1],INF,sizeof dp[l&1]);
		for(int i=-off;i<=off;++i){
    		//if(v+i<0 || v+i>=26)continue;
    		for(int j=-off;j<=off;++j){
	    		//if(w+j<0 || w+j>=26)continue;
	    		if((v+i+26)%26==(w+j+26)%26)continue;
	    		for(int k=-off;k<=off;++k){
	    			//if(u+k<0 || u+k>=26)continue;
	    			if((v+i+26)%26==(u+k+26)%26 || (w+j+26)%26==(u+k+26)%26)continue;
	    			dp[l&1][j+off][k+off]=min(dp[l&1][j+off][k+off],dp[(l-1)&1][i+off][j+off]+abs(k));
				}
    		}
    	}
    }
    int ans=INF;
    for(int i=0;i<2*off+1;++i){
    	for(int j=0;j<2*off+1;++j){
    		ans=min(ans,dp[(n-1)&1][i][j]);
    	}
    }
    printf("%d\n",ans);
    return 0;
}
