#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10,M=N<<1;
int n,m,mx,pos,p[M],l[M],r[M],ans;
char s[M],t[N];
int main(){
    scanf("%s",t+1);
    n=strlen(t+1);
    s[0]='$';//串首串尾需不同
    s[++m]='#';
    for(int i=1;i<=n;++i){
    	s[++m]=t[i];
		s[++m]='#';
    }
    for(int i=1;i<=m;++i){
        if(i<mx){
        	p[i]=min(p[2*pos-i],mx-i);
        }
        else{
        	p[i]=1;
        }
        while(s[i-p[i]]==s[i+p[i]]){
            p[i]++;
        }
        if(i+p[i]>mx){
            pos=i;
            mx=i+p[i];
        }
        //printf("i:%d l:%d r:%d\n",i,i-p[i]+1,i+p[i]-1);
        l[i-p[i]+1]=max(l[i-p[i]+1],p[i]-1);//把标记打在#号上 回文串长度
        r[i+p[i]-1]=max(r[i+p[i]-1],p[i]-1);
    }
    for(int i=1;i<=m;i+=2){
    	l[i]=max(l[i],l[i-2]-2);
    }
	for(int i=m;i>=1;i-=2){
		r[i]=max(r[i],r[i+2]-2);
	}
	for(int i=1;i<=m;i+=2){//枚举#号
		//printf("i:%d l:%d r:%d\n",i,l[i],r[i]);
		if(l[i] && r[i]){
			ans=max(ans,l[i]+r[i]);
		}
	}
	printf("%d\n",ans);
    return 0;
}
