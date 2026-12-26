#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
char s[5],t[5],w[5];
int main(){
    scanf("%s%s%s",s,t,w);
    for(int i=0;i<2;++i){
        for(int j=0;j<2;++j){
            if(s[i]==w[0] && t[j]==w[1]){
                puts("Yes");
                return 0;
            }
        }
    }
    puts("No");
    return 0;
}