#include<bits/stdc++.h>
using namespace std;
const int N=1e4+10;
int T,n;
int hao,huai,res[N];
vector<int>ans;
int one,two,a[7],b[5];
int ask(int a,int b,int c){
    printf("? %d %d %d\n",a,b,c);
    fflush(stdout);
    int v;
    scanf("%d",&v);
    return v;
}
void solve(){
    if(b[1] || b[2])huai=a[1];//被01翻了，说明a[2]和a[3]一个0一个1，a[1]是0
	else huai=a[2];//01都翻不过来，说明a[2]和a[3]都是0
	if(!b[3] || !b[4])hao=a[4];//被01翻了，说明a[5]和a[6]一个0一个1，a[4]是1
	else hao=a[5];//01都翻不过来，说明a[5]和a[6]都是1
    ans.clear();ans.push_back(huai);
    for(int i=1;i<=n;i+=3){
        if(i==one || i==two){
            for(int j=i;j<i+3;++j){
                if(j==huai || j==hao)continue;
                int v=ask(huai,hao,j);
                if(v==0)ans.push_back(j);
            }
            continue;
        }
        int x,y;
        if(res[i]==0){
            x=ask(i,i+1,hao);
            if(x==0){
                ans.push_back(i);
                ans.push_back(i+1);
                y=ask(i+2,hao,huai);
                if(y==0)ans.push_back(i+2);
            }
            else{
                ans.push_back(i+2);
                y=ask(i+1,huai,hao);
                if(y==1)ans.push_back(i);
                else ans.push_back(i+1);
            }
        }
        else{
            x=ask(i,i+1,huai);
            if(x==1){
                y=ask(i+2,hao,huai);
                if(y==0)ans.push_back(i+2);
            }
            else{
                y=ask(i+1,huai,hao);
                if(y==1)ans.push_back(i);
                else ans.push_back(i+1);
            }
        }
    }
    printf("! ");
    printf("%d",(int)ans.size());
    for(auto &v:ans){
        printf(" %d",v);
    }
    puts("");
    fflush(stdout);
}
int main(){
    scanf("%d",&T);
    while(T--){
        scanf("%d",&n);
        one=two=-1;
        for(int i=1;i<=n;i+=3){
            int v=ask(i,i+1,i+2);
            res[i]=v;
            if(v==0 && one==-1)one=i;
            if(v==1 && two==-1)two=i;
        }
        a[1]=one;a[2]=one+1;a[3]=one+2;
        a[4]=two;a[5]=two+1;a[6]=two+2;
        b[1]=ask(a[2],a[3],a[5]);
        b[2]=ask(a[2],a[3],a[6]);
        b[3]=ask(a[3],a[5],a[6]);
        b[4]=ask(a[2],a[5],a[6]);
        solve();
    }
    return 0;
}
