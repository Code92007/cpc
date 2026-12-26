#include<bits/stdc++.h>
using namespace std;
const int N=10010;
int n,diff,prerev,add[N];
char s[N],t[N];
vector<pair<int,int>> r;
int main(){
    scanf("%d%s%s",&n,s+1,t+1);
    for(int i=1;i<=n;++i){
        int w=(s[i]=='1'?1:-1);
        if(diff+w>1 || diff+w<-1){
            r.push_back({1,i-1});
            add[i-1]++;
            diff=-diff;
        }
        diff+=w;
    }
    for(int i=n;i>=1;--i){
        add[i]+=add[i+1];
        if(add[i]%2)s[i]^='0'^'1';
    }
    for(int i=n;i>=1;--i){
        if(prerev%2)s[i]^='0'^'1';
        if(s[i]!=t[i]){
            if(i%2)r.push_back({1,i});
            else{
                int x=i/2;
                if(x%2==0)x--;
                r.push_back({1,x});
                r.push_back({x+1,i});
            }
            prerev++;
        }
    }
    printf("%d\n",(int)r.size());
    for(auto &[l,x]:r){
        printf("%d %d\n",l,x);
    }
    return 0;
}
