#include<iostream>
#include<vector>
#include<algorithm>
#include<set>
using namespace std;
typedef long long ll;
const int N=5e5+10;
int t,n,r[N];
ll dp[N];
char s[N];
void sol(){
    scanf("%d%s",&n,s+1);
    s[0]='#';s[n+1]='$';
    vector<int>q;
    ll ans=0;
    int p=0;
    for(int i=1;i<=n;++i){
        dp[i]=r[i]=0;
        if(p+r[p]>i)r[i]=min(p+r[p]-i,r[2*p-i]);
        while(s[i+r[i]]==s[i-1-r[i]])r[i]++;
        if(i+r[i]>p+r[p])p=i;
        q.push_back(i);
        //printf("i:%d r:%d\n",i,r[i]);
        while(!q.empty() && q.back()+r[q.back()]<=i)q.pop_back();
        if(!q.empty()){
            int v=q.back(),x=i-v+1;
            //printf("i:%d v:%d r:%d pos:%d\n",i,v,x,i-2*x);
            if(i-2*x>=0)dp[i]=dp[i-2*x]+1;
        }
        //printf("i:%d dp:%lld\n",i,dp[i]);
        ans+=dp[i];
    }
    printf("%lld\n",ans);
}
int main(){
    scanf("%d",&t);
    while(t--){
        sol();
    }
    return 0;
}
