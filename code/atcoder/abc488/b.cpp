#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
char s[105];
int t[26];
int main(){
    scanf("%s",s);
    int n=strlen(s);
    for(int i=0;i<n;++i){
        t[s[i]-'a']++;
    }
    for(int i=0;i<26;++i){
        if(t[i])putchar(i+'a');
    }
    return 0;
}