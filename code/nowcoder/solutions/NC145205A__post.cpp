#include<bits/stdc++.h>
using namespace std;
const int N=5,M=24,K=53,L=16;
int a[N],b[N],p[M][N],fac[N]={1,1,2,6,24};
char op[L],s[L],name[K][L],suit[]="SHDC";
const char *rk[]={"A","2","3","4","5","6","7","8","9","10","J","Q","K"};

int read(){
    scanf("%s",s);
    if(s[0]=='J')return 52;
    int u=strchr(suit,s[0])-suit,v;
    if(s[1]=='A')v=0;
    else if(s[1]=='J')v=10;
    else if(s[1]=='Q')v=11;
    else if(s[1]=='K')v=12;
    else v=atoi(s+1)-1;
    return u*13+v;
}

void enc(){
    for(int i=0;i<5;++i){
        a[i]=read();
    }
    sort(a,a+5);
    int id=4,k=0;
    if(a[4]!=52){
        int sum=0;
        for(int i=0;i<5;++i){
            sum+=a[i];
        }
        id=sum%5;
        k=(a[id]-id)/5+1;
    }
    int cnt=0;
    for(int i=0;i<5;++i){
        if(i!=id)b[cnt++]=a[i];
    }
    printf("%s",name[a[id]]);
    for(int i=0;i<4;++i){
        printf(" %s",name[b[p[k][i]]]);
    }
    puts("");
}

void dec(){
    int k=0,sum=0;
    for(int i=0;i<4;++i){
        a[i]=read();
        b[i]=a[i];
        sum+=a[i];
    }
    for(int i=0;i<4;++i){
        for(int j=i+1;j<4;++j){
            if(a[j]<a[i])k+=fac[3-i];
        }
    }
    if(!k){
        puts("JOKER");
        return;
    }
    sort(b,b+4);
    int x=5*(k-1)+(5-sum%5)%5;
    for(int i=0;i<4;++i){
        if(b[i]<=x)++x;
    }
    puts(name[x]);
}

int main(){
    for(int i=0;i<4;++i){
        for(int j=0;j<13;++j){
            sprintf(name[i*13+j],"%c%s",suit[i],rk[j]);
        }
        b[i]=i;
    }
    strcpy(name[52],"JOKER");
    int cnt=0;
    do{
        for(int i=0;i<4;++i){
            p[cnt][i]=b[i];
        }
        ++cnt;
    }while(next_permutation(b,b+4));
    int T;
    scanf("%s%d",op,&T);
    while(T--){
        if(op[0]=='h')enc();
        else dec();
        fflush(stdout);
    }
    return 0;
}
