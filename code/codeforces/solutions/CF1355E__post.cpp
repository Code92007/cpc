#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1e5+10;
int n,add,sub,mix,h[N],l,r;
ll cal(int x){
    ll y=0,z=0,sm,v;//add sub
    for(int i=1;i<=n;++i){
        if(h[i]<x)y+=x-h[i];
        else z+=h[i]-x;
    }
    sm=min(y,z);y-=sm;z-=sm;
    v=y*add+z*sub+sm*mix;
    //printf("x:%d cal:%lld\n",x,v);
    return v;
}
int main()
{
    scanf("%d",&n);
    scanf("%d%d%d",&add,&sub,&mix);
    mix=min(mix,add+sub);
    l=1e9+1;r=-1;
    for(int i=1;i<=n;++i){
        scanf("%d",&h[i]);
        l=min(l,h[i]);r=max(r,h[i]);
    }
    while(r-l>2){//考虑[1,3]时m=mm 但1为最小点
        int m=(l+r)/2,mm=(m+r)/2;//m=mm时有r-l<=2
        if(cal(m)<cal(mm))r=mm-1;
        else l=m+1;
    }
    ll ans=cal(l);
    for(int i=l+1;i<=r;++i){
        ans=min(ans,cal(i));
    }
    printf("%lld\n",ans);
	return 0;
}
