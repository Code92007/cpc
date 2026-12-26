#include<bits/stdc++.h>
using namespace std;
int t;
char s[35];
int main(){
    scanf("%d",&t);
    while(t--){
        int n;
        scanf("%d%s",&n,s);
        scanf("%s",s);
        int cnt=0,res=0;
        for(int i=1;i<n;++i){
            if(s[i]==s[i-1])cnt++;
            else res+=(cnt>0),cnt=0;
        }
        res+=(cnt>0);
        printf("%d\n",res);
    }
    return 0;
}