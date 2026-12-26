#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
int t,n,cnt[3][2];
char s[3][N*2],ans[N*3];
void con(char *s,char *t,char x){
    int c=0;
    for(int i=0,j=0;i<2*n || j<2*n;i++,j++){
        while(i<2*n && s[i]!=x)ans[c++]=s[i++];
        while(j<2*n && t[j]!=x)ans[c++]=t[j++];
        if(i>=2*n && j>=2*n)break;
        ans[c++]=x;
    }
    ans[c++]='\0';
    printf("%s\n",ans);
}
void solve(){
    for(int i=0;i<3;++i){
        for(int j=i+1;j<3;++j){
            for(int k=0;k<2;++k){
                if(cnt[i][k]>=n && cnt[j][k]>=n){
                    con(s[i],s[j],k+'0');
                    return;
                }
            }
        }
    }
}
int main(){
    scanf("%d",&t);
    while(t--){
        scanf("%d",&n);
        memset(cnt,0,sizeof cnt);
        for(int i=0;i<3;++i){
            scanf("%s",s[i]);
            for(int j=0;j<2*n;++j){
                cnt[i][s[i][j]-'0']++;
            }
        }
        solve();
    }
    return 0;
}
