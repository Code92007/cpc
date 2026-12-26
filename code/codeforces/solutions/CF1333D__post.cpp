#include<bits/stdc++.h>
using namespace std;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define sci(a) scanf("%d",&(a))
#define pb push_back
#define SZ(x) (int)(x.size())
const int N=3e3+10;
int n,k,mn,mx,now;
char s[N];
vector<int>tmp;
vector<vector<int> >q;
int main(){
    sci(n),sci(k);
    scanf("%s",s+1);
    while(1){
        tmp.clear();
        rep(i,1,n){
            if(s[i]=='R' && s[i+1]=='L'){
                tmp.pb(i);
                swap(s[i],s[i+1]);
                i+=1;//避免连锁反应
                mx++;
            }
        }
        if(!SZ(tmp))break;
        q.pb(tmp);
    }
    mn=SZ(q);
    if(!(mn<=k && k<=mx)){
        puts("-1");
    }
    else{
        rep(i,0,mn-1){
            while(!q[i].empty() && k>mn-i){//[i,mn-1]最少需要mn-i次 大于这个次数时均可一个一个浪费 等于这个次数时再整个整个用
                k--;
                printf("%d %d\n",1,q[i].back());
                q[i].pop_back();
            }
            //必在某个q[i]还剩余的时候 达到K=mn-i
            if(!q[i].empty()){
                k--;
                printf("%d",SZ(q[i]));
                for(auto x:q[i]){
                    printf(" %d",x);
                }
                puts("");
            }
        }
    }
	return 0;
}
