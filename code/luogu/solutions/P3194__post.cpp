#include<bits/stdc++.h>
using namespace std;
typedef double db;
const db eps=1e-8;
const int N=5e4+10;
struct line{
    db k,b;
    int id;
}l[N],stk[N];
bool ok[N];
int n,c;
bool cmp(line a,line b){
    return a.k<b.k||(fabs(a.k-b.k)<eps && a.b<b.b);
}
db crossx(line a,line b){
    return (b.b-a.b)/(a.k-b.k);
}
int main(){
    scanf("%d",&n);
    for(int i=1;i<=n;++i){
        scanf("%lf%lf",&l[i].k,&l[i].b);
        l[i].id=i;
    }
    sort(l+1,l+n+1,cmp);
    for(int i=1;i<=n;++i){
        while(c){
            //这里可以统一写作b1*k2<=b2*k1 注意分母符号 但要求分开考虑c>1和c=1
            if(fabs(stk[c].k-l[i].k)<eps)c--;
            else if(c>1 && crossx(stk[c],l[i])<=crossx(stk[c-1],stk[c]))c--;
            else break;
        }
        stk[++c]=l[i];
    }
    for(int i=1;i<=c;++i){
        ok[stk[i].id]=1;
    }
    for(int i=1;i<=n;++i){
        if(ok[i]){
            printf("%d ",i);
        }
    }
    return 0;
}
