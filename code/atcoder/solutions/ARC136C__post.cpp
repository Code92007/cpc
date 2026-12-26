#include<iostream>
#include<algorithm>
using namespace std;
const int N=2e5+10;
typedef long long ll;
int n,a[N];
ll ans;
int main(){
    scanf("%d",&n);
    for(int i=1;i<=n;++i){
        scanf("%d",&a[i]);
    }
    if(n==1){
        printf("%d\n",a[1]);
        return 0;
    }
    for(int i=2;i<=n;++i){
        ans+=max(0,a[i]-a[i-1]);
    }
    ans+=max(0,a[1]-a[n]);
    ans=max(ans,1ll*(*max_element(a+1,a+n+1)));
    printf("%lld\n",ans);
    return 0;
}
