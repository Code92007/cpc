#include<iostream>
#include<vector>
#include<algorithm>
#include<set>
#include<map>
#include<queue>
using namespace std;
typedef long long ll;
const int N=5e5+10,up=1e9;
int t,n;
void sol(){
    scanf("%d",&n);
    if(n==2){
        puts("No");
        return;
    }
    if(n==1){
        puts("Yes\n1");
        return;
    }
    vector<int>ans;
    bool no=0;
    for(int i=1;i<n;++i){
        ans.push_back(i*(i+1));
        no|=(i*(i+1)==n);
    }
    if(no){
        ans.pop_back();
        ans.push_back(n-1);
        for(auto &v:ans)v*=2;
        ans.push_back(2);
    }
    else{
        ans.push_back(n);
    }
    puts("Yes");
    for(auto &v:ans)printf("%d ",v);
    puts("");
}
int main(){
    scanf("%d",&t);
    while(t--){
        sol();
    }
    return 0;
}
