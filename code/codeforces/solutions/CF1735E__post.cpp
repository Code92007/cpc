#include<bits/stdc++.h>
using namespace std;
const int N=1e3+10,off=-1e9;
int t,n,v,pos[N],a[N],b[N],p1,p2,dis;
bool check(int x){
    int c=0;
    map<int,int>mp;
	for(int i=0;i<n;i++)mp[b[i]]++;
	for(int i=n-1;i>=0;--i){
		if(x<=1e9-a[i]&&mp[a[i]+x]){
			mp[a[i]+x]--;
            pos[c++]=p1-a[i];
		}
		else if(a[i]>x&&mp[a[i]-x]){
			mp[a[i]-x]--;
            pos[c++]=p1+a[i];
		}
		else if(mp[x-a[i]]){
			mp[x-a[i]]--;
            pos[c++]=p1+a[i];
		}
		else return 0;
	}
    cout<<"YES"<<endl;
    int mn=min(p1,p2);
    for(int i=0;i<n;++i)mn=min(mn,pos[i]);
    for(int i=0;i<n;++i){
        cout<<pos[i]-mn<<(i==n-1?'\n':' ');
    }
    cout<<p1-mn<<" "<<p2-mn<<endl;
    return 1;
}
void solve(){
    cin>>n;
    for(int j=0;j<n;++j)cin>>a[j];
    for(int j=0;j<n;++j)cin>>b[j];
    sort(a,a+n);sort(b,b+n);
    for(int i=0;i<n;++i){
        dis=abs(b[i]-a[n-1]);
        p1=off,p2=off+dis;
        if(check(dis))return;
        dis=abs(b[i]+a[n-1]);
        p1=off,p2=off+dis;
        if(check(dis))return;
    }
    cout<<"NO"<<endl;
}
int main(){
    cin>>t;
    while(t--){
        solve();
    }
    return 0;
}
