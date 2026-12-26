#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=2e5+5;
struct Point{
    int x,y;
}p[N];
int n,m;
ll cross(Point o,Point a,Point b){
    return 1ll*(a.x-o.x)*(b.y-o.y)-1ll*(a.y-o.y)*(b.x-o.x);
}
int binary(Point *p,Point &tp){
    //条件：p点集必须是顺时针或者逆时针
    //（注意3点共线下的点也必须满足这个条件）
    //（如果有3点共线极角序不能完成该条件）
    int l=0,r=n-1;
    while(l<r){
        int m=(l+r)>>1;
        ll c1=cross(p[0],p[m],tp);
        ll c2=cross(p[0],p[(m+1)%n],tp);
        ll c3=cross(p[m],p[(m+1)%n],tp);
        if(c1>=0 && c2<=0 && c3>=0){
            if(!c3 || (m==1 && !c1) || (m==n-2 && !c2))return 0;
            return 1;
        }
        if(c1>=0)l=m+1;
        else r=m;
    }
    return -1;
}
int main(){
    scanf("%d",&n);
    for(int i=0;i<n;i++){
        scanf("%d%d",&p[i].x,&p[i].y);
    }
    scanf("%d",&m);
    p[n]=p[0];
    while(m--){
        Point tp;
        scanf("%d%d",&tp.x,&tp.y);
        int v=binary(p,tp);
        if(v==1)puts("IN");
        else if(v==0)puts("ON");
        else puts("OUT");
    }
    return 0;
}
