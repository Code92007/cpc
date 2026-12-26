#include<bits/stdc++.h>
using namespace std;
const int N=2e5+10;
int n,a[N],fi[N],las[N],c,x,ans;
struct node{
    int l,r;
}e[N];
bool operator<(node a,node b){
    if(a.l!=b.l)return a.l<b.l;
    return a.r>b.r;
}
int main(){
    scanf("%d",&n);
    for(int i=1;i<=n;++i){
        scanf("%d",&a[i]);
        if(!fi[a[i]])fi[a[i]]=i;
        las[a[i]]=i;
    }
    for(int i=1;i<=n;++i){
        if(fi[i])e[++c]={fi[i],las[i]};
    }
    sort(e+1,e+c+1);
    for(int i=1;i<=c;){
        int nowr=e[i].r,j=i;
        e[++x]=e[i];
        while(j+1<=c && e[j+1].l<=nowr){
            if(e[j+1].r>nowr)e[++x]=e[j+1];//去掉被完整包含的线段,如:[1,5][2,4],删[2,4]
            nowr=max(nowr,e[j+1].r);
            j++;
        }
        i=j+1;
    }
    c=x;
    for(int i=1;i<=c;){
        int nowr=e[i].r,j=i,del=0;
        while(j+1<=c && e[j+1].l<=nowr){
            if(j+2<=c && e[j+2].l<=nowr)del++;//去掉被一前一后包含的线段,如:[1,5][2,6][3,7],删[2,6]
            else nowr=max(nowr,e[j+1].r);
            j++;
        }
        ans+=max(0,nowr-e[i].l+1-(j-i+1-del+1));//剩下j-i+1-del段 共有j-i+1-del+1个点不可删
        i=j+1;
    }
    printf("%d\n",ans);
    return 0;
}
