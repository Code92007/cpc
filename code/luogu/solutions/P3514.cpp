#include<bits/stdc++.h>
using namespace std;
typedef pair<int,int> P;
const int N=1e6+10,M=2*N;
int n,m,sum,fir,las;
char s[N];
P ans[M];

int main(){
    scanf("%d%d%s",&n,&m,s+1);
    for(int i=1;i<=n;++i){
        if(s[i]=='W'){
            if(!fir)fir=i;
            las=i;
            sum++;
        }
        else sum+=2;
    }
    int l=1,r=n;
    while(l<=r){
        ans[sum]=P(l,r);
        if(s[l]=='T' && s[r]=='T'){
            if(!las || fir-l<=r-las)l++;
            else r--;
            sum-=2;
        }
        else if(s[l]=='W' && s[r]=='W'){
            l++;
            sum--;
        }
        else{
            if(s[l]=='T'){
                ans[sum-1]=P(l,r-1);
                l++;
            }
            else{
                ans[sum-1]=P(l+1,r);
                r--;
            }
            sum-=2;
        }
    }
    while(m--){
        int x;
        scanf("%d",&x);
        if(x<=0 || x>2*n || !ans[x].first)puts("NIE");
        else printf("%d %d\n",ans[x].first,ans[x].second);
    }
    return 0;
}
