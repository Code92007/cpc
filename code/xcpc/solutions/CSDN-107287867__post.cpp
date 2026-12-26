#include <bits/stdc++.h>
using namespace std;
typedef pair<int,int>P;
typedef long long ll;
int T,a,b,c;
bool ok(int x){
    int la=a-x,lb=b-x,lc=c,mx=(x+1)/2,ans=0;
    ans+=min(mx,la);ans+=min(mx,lb);ans+=min(mx,lc);
    return ans>=x;
}
int main(){
    scanf("%d",&T);
    while(T--){
        scanf("%d%d%d",&a,&b,&c);
        int l=0,r=min(a,b);
        while(l<=r){
            int mid=(l+r)/2;
            if(ok(mid))l=mid+1;
            else r=mid-1;
        }
        printf("%d\n",r);
    }
    return 0;
}
