#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=5e3+10;
int n;
ll v;
vector<ll>a,b,sa;
vector<ll>dfs(vector<ll>step,vector<ll>bomb){
    if(bomb.empty())return step;
    ll sum=accumulate(step.begin(),step.end(),0ll);
    ll maxStep=step.back(),rightBomb=bomb.back();
    ll smallSum=sum-maxStep;//去掉最大的之后，剩下的和smallSum
    // 情况一：忽略最右炸弹rightBomb之后，smallSum是安全的
    // 这可以dfs(step-1,bomb-1)，然后考虑最后一个加在哪里
    // 钦定最后一步插入位置，绕开rightBomb
    if(!binary_search(bomb.begin(),bomb.end()-1,smallSum)){
        step.pop_back(),bomb.pop_back();
        vector<ll>sub=dfs(step,bomb);
        int sz=sub.size();
        ll now=0;
        for(int i=0;i<sz;++i){
            now+=sub[i];
            if(now==rightBomb){//前缀和会踩到被恢复后的rightBomb，那么插入到这个位置
                sub.insert(sub.begin()+i,maxStep);
                return sub;
            }
        }
        sub.push_back(maxStep);//如果并没有踩到rightBomb，那么接到最后
        return sub;
    }
    // 情况二：smallSum有炸弹，并且它右边还有rightBomb
    // 这可以考虑n-1个里挑一个和最大的绕开剩下至多n-2个炸弹（不含smallSum）
    // 然后可以dfs(step-2,bomb-2)
    // 钦定最后两步，并且至少绕开smallSum和rightBomb
    int p=bomb.size()-1,q=p,pos=-1;
    int sz=step.size()-1;//不考虑maxStep时的其他step
    for(int i=0;i<sz;++i){
        ll lastTwo=smallSum-step[i],lastOne=sum-step[i];//新的倒数第二步落点、倒数第一步落点
        //且均随着step[i]单增而单减，所以可以双指针
        while(p>=0 && bomb[p]>lastTwo)p--;
        while(q>=0 && bomb[q]>lastOne)q--;
        if(p>=0 && bomb[p]==lastTwo)continue;
        if(q>=0 && bomb[q]==lastOne)continue;
        pos=i;
        break;
    }
    ll lastStep=step[pos];
    ll nowSum=sum-maxStep-lastStep;
    step.pop_back();
    step.erase(step.begin()+pos);
    bomb.erase(lower_bound(bomb.begin(),bomb.end(),nowSum),bomb.end());//把>=nowSum的bomb都删了，递归子情况
    vector<ll>sub2=dfs(step,bomb);
    sub2.push_back(maxStep);
    sub2.push_back(lastStep);
    return sub2;
}
int main(){
    scanf("%d",&n);
    for(int i=1;i<=n;++i){
        scanf("%lld",&v);
        a.push_back(v);
    }
    for(int i=1;i<n;++i){
        scanf("%lld",&v);
        b.push_back(v);
    }
    sort(a.begin(),a.end());
    sort(b.begin(),b.end());
    vector<ll>step=dfs(a,b);
    for(auto &v:step){
        printf("%lld ",v);
    }
    puts("");
    return 0;
}
