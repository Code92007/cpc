//#include<bits/stdc++.h>
#include<iostream>
#include<cstdio>
#include<vector>
#include<queue>
#include<map>
#include<set>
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
const int N=3e5+10,mod=998244353;
int n,j,nex[N],fa[N],top[N];
ll sum,ans,s[N],a[N],b[N];
bool used[N];
int main(){
    sci(n);
    j=nex[0]=top[0]=-1;
    rep(i,0,n-1){
        scanf("%lld%lld%lld",&s[i],&a[i],&b[i]);
        int x=j;
        s[i]=(s[i]+ans)%n;
        while(j!=-1 && s[i]!=s[j]){//[0,j)是已经和[i-j,i)完全匹配了
            j=nex[j];
        }
		nex[i+1]=++j;
        if(i+1-nex[i+1]==nex[i+1]-nex[nex[i+1]])top[i+1]=top[nex[i+1]];
        else top[i+1]=nex[i+1];

        sum+=b[i];
        while(x!=-1){
            if(s[i]==s[x]){
                if(s[nex[x]]==s[i])x=top[x];//直接跳到这个等差数列的链头
                else x=nex[x];//等差数列临界，跳到前一个等差数列
            }
            else{//至少跳了一个等差数列
                sum-=b[i-x];
                x=nex[x];
            }
        }
        ans+=sum*a[i];
        printf("%lld\n",ans);
    }
    return 0;
}
