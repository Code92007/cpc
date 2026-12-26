#include<bits/stdc++.h>
using namespace std;
int t,n;
int main()
{
    scanf("%d",&t);
    while(t--)
    {
        scanf("%d",&n);
        for(int i=1;i<n;++i)puts("0");
        printf("%lld\n",1ll<<(1ll*n*(n-1)/2));
    }
   return 0;
}
