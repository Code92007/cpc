#include<iostream>
#include<cstdio>
#include<cstring>
using namespace std;
typedef long long ll;
int t,len[27];
bool vis[27];
char s[27];
int main(){
    scanf("%d",&t);
    while(t--){
        scanf("%s",s);
        memset(vis,0,sizeof vis);
        memset(len,0,sizeof len);
        for(int i=0;i<26;++i){
            int v=s[i]-'A',cnt=0;
            for(;!vis[v];v=s[v]-'A'){
                vis[v]=1;
                cnt++;
            }
            len[cnt]++;
        }
        bool ok=1;
        for(int i=2;i<=26;i+=2){
            if(len[i]%2){
                ok=0;
                break;
            }
        }
        puts(ok?"Yes":"No");
    }
    return 0;
}
