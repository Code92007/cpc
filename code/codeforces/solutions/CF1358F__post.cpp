#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=2e5;
#define rep(i,a,b) for(int i=(a);i<=(b);++i)
#define per(i,a,b) for(int i=(a);i>=(b);--i)
#define sci(a) scanf("%d",&(a))
int n;
ll a[N+5],b[N+5],cntp;
string res;
void out(bool x){
    if(!x)puts("IMPOSSIBLE");
    else{
        if(cntp>N){
            puts("BIG");
            printf("%lld\n",cntp);
        }
        else{
            puts("SMALL");
            reverse(res.begin(),res.end());
            printf("%d\n%s\n",(int)res.size(),res.c_str());
        }
    }
}
bool ok(){
    bool sm=1;
    rep(i,1,n){
        sm&=(a[i]==b[i]);
    }
    if(sm)return 1;
    sm=1;
    rep(i,1,n){
        sm&=(a[i]==b[n+1-i]);
    }
    if(sm){
        if(cntp<=N){
            res+='R';
        }
        return 1;
    }
    return 0;
}
bool solve2(){
    ll x=min(a[1],a[2]),y=max(a[1],a[2]);
    while(1){
        if(ok())return 1;
        if(b[1]<b[2]){
            ll t=0;
            if(b[1]<x){
                return 0;
            }
            else if(b[1]==x){//如果最小值已经对齐
                t=(b[2]-y)/b[1];//b[2]->y(令b2至少为y,尝试令最大值对齐)
            }
            else{
                t=(b[2]-1)/b[1];//b[2]->(b[2]%b[1])(且令b2至少为1)
            }
            if(t<=0){//已经不能进行这样的操作了
                return 0;
            }
            else{
                b[2]-=t*b[1];
                if((cntp+=t)<=N){
                    res+=string(t,'P');
                }
            }
        }
        else if(b[1]>b[2]){
            swap(b[1],b[2]);
            if(cntp<=N){
                res+='R';
            }
        }
        else{
            return 0;
        }
    }
}
bool solve3(){
    while(1){
        if(ok())return 1;
        bool u=1,d=1;//up down
        rep(i,1,n-1){
            u&=(b[i]<b[i+1]);
            d&=(b[i]>b[i+1]);
        }
        if(u){
            per(i,n,2){
                b[i]-=b[i-1];
            }
            if((++cntp)<=N){
                res+='P';
            }
        }
        else if(d){
            reverse(b+1,b+n+1);
            if(cntp<=N){
                res+='R';
            }
        }
        else{
            return 0;
        }
    }
}
int main(){
    sci(n);
    rep(i,1,n)scanf("%lld",&a[i]);
    rep(i,1,n)scanf("%lld",&b[i]);
    if(n==1)out(a[1]==b[1]);
    else if(n==2)out(solve2());
    else out(solve3());
    return 0;
}
