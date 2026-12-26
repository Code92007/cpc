// Problem: F - Xor Shift
// Contest: AtCoder - AtCoder Beginner Contest 150
// URL: https://atcoder.jp/contests/abc150/tasks/abc150_f
// Memory Limit: 1024 MB
// Time Limit: 2000 ms
//
// Powered by CP Editor (https://cpeditor.org)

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
#define scll(a) scanf("%lld",&(a))
#define pt(a) printf("%d",a);
#define pte(a) printf("%d\n",a)
#define ptlle(a) printf("%lld\n",a)
const int N=2e5+10,M=4e5+10;
int n,a[N],b[N],net[N],ex[N],s1[M],s2[N];
vector<P>ans;
void extkmppre(int s[],int len){
	int i=0,j,pos;
	net[0]=len;
	while(i+1<len&&s[i]==s[i+1])i++;
	net[1]=i,pos=1;
	rep(i,2,len-1){
		if(net[i-pos]+i<net[pos]+pos){
			net[i]=net[i-pos];
		}
		else{
			j=net[pos]+pos-i;
			if(j<0)j=0;
			while(i+j<len&&s[j]==s[i+j])j++;
			net[i]=j,pos=i;
		}
	}
}
void extkmp(int s1[],int s2[],int l1,int l2){
	int i=0,j,pos;
	extkmppre(s2,l2);
	while(i<l2&&i<l1&&s1[i]==s2[i])i++;
	ex[0]=i,pos=0;
	if(ex[0]==l2)ans.pb(P(0,a[0]^b[0]));
	rep(i,1,l1-1){
		if(net[i-pos]+i<ex[pos]+pos){
			ex[i]=net[i-pos];
		}
		else{
			j=ex[pos]+pos-i;
			if(j<0)j=0;
			while(i+j<l1&&j<l2&&s1[i+j]==s2[j])j++;
			ex[i]=j,pos=i;
		}
		if(ex[i]==l2)ans.pb(P(i,a[i]^b[0]));
	}
}
int main(){
	sci(n);
	rep(i,0,n-1)sci(a[i]);
	rep(i,0,n-1)sci(b[i]);
	rep(i,0,n-1){
		s1[i]=a[i]^a[(i+1)%n];
		s1[i+n]=s1[i];
	}
	rep(i,0,n-1)s2[i]=b[i]^b[(i+1)%n];
	extkmp(s1,s2,2*n,n);
	if(!ans.empty() && ans.back().fi>=n)ans.pop_back();//aa a，匹配位置重复算了两次
	for(auto &x:ans){
		printf("%d %d\n",x.fi,x.se);
	}
    return 0;
}
