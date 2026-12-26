#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
int n,a,b,c,op[N],ans[N],cnt;
char s[5];
int g(){
    if(strcmp(s,"AB")==0)return 1;
    if(strcmp(s,"AC")==0)return 2;
    if(strcmp(s,"BC")==0)return 3;
}
bool solve(){
    if(a+b+c==0)return 0;
    if(a+b+c==1){
        for(int i=1;i<=n;++i){
            if(op[i]==1){
                if(a==0 && b==0)return 0;
                if(a==0)ans[++cnt]=0,a++,b--;
                else ans[++cnt]=1,b++,a--;
            }
            else if(op[i]==2){
                if(a==0 && c==0)return 0;
                if(a==0)ans[++cnt]=0,a++,c--;
                else ans[++cnt]=2,c++,a--;
            }
            else if(op[i]==3){
                if(b==0 && c==0)return 0;
                if(b==0)ans[++cnt]=1,b++,c--;
                else ans[++cnt]=2,c++,b--;
            }
        }
        return 1;
    }
    if(a+b+c>=2){
        for(int i=1;i<=n;++i){
            if(op[i]==1){
                if(a==0 && b==0)return 0;
                if(a==1 && b==1 && i+1<=n && op[i+1]!=op[i]){
                    if(op[i+1]==2){
                        ans[++cnt]=0,a++,b--;
                    }
                    else if(op[i+1]==3){
                        ans[++cnt]=1,b++,a--;
                    }
                }
                else{
                    if(a<b)ans[++cnt]=0,a++,b--;
                    else ans[++cnt]=1,b++,a--;
                }
            }
            else if(op[i]==2){
                if(a==0 && c==0)return 0;
                if(a==1 && c==1 && i+1<=n && op[i+1]!=op[i]){
                    if(op[i+1]==1){
                        ans[++cnt]=0,a++,c--;
                    }
                    else if(op[i+1]==3){
                        ans[++cnt]=2,c++,a--;
                    }
                }
                else{
                    if(a<c)ans[++cnt]=0,a++,c--;
                    else ans[++cnt]=2,c++,a--;
                }
            }
            else if(op[i]==3){
                if(b==0 && c==0)return 0;
                if(b==1 && c==1 && i+1<=n && op[i+1]!=op[i]){
                    if(op[i+1]==1){
                        ans[++cnt]=1,b++,c--;
                    }
                    else if(op[i+1]==2){
                        ans[++cnt]=2,c++,b--;
                    }
                }
                else{
                    if(b<c)ans[++cnt]=1,b++,c--;
                    else ans[++cnt]=2,c++,b--;
                }
            }
        }
        return 1;
    }
}
int main(){
    scanf("%d%d%d%d",&n,&a,&b,&c);
    for(int i=1;i<=n;++i){
        scanf("%s",s);
        op[i]=g();
    }
    if(!solve())puts("No");
    else{
        puts("Yes");
        for(int i=1;i<=n;++i){
            printf("%c\n",ans[i]+'A');
        }
    }
    return 0;
}
