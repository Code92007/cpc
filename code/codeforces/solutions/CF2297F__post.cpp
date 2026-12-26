#include<bits/stdc++.h>
using namespace std;

const int N=5e5+10;
int n,q,p[N],id[N],f[N];
set<int> s,bad,odd,even;

void update(set<int>::iterator it){
    auto j=next(it);
    if(j!=s.end() && id[*it]>id[*j])bad.insert(*it);
    else bad.erase(*it);
}

void add(int x){
    if(x&1)odd.insert(x);
    else even.insert(x);
    auto it=s.insert(x).first;
    update(it);
    if(it!=s.begin())update(prev(it));
}

void del(int x){
    if(x&1)odd.erase(x);
    else even.erase(x);
    bad.erase(x);
    auto it=s.erase(s.find(x));
    if(it!=s.begin())update(prev(it));
}

bool check(){
    if(even.empty() || odd.empty())return true;
    int a=*even.begin(),b=*odd.rbegin();
    auto it=bad.lower_bound(a);
    return it==bad.end() || *it>=b;
}

void sol(){
    s.clear(),bad.clear();
    odd.clear(),even.clear();
    scanf("%d",&n);
    for(int i=1;i<=n;++i){
        scanf("%d",&p[i]);
        id[p[i]]=i;
    }
    int l=1;
    for(int r=1;r<=n;++r){
        add(p[r]);
        while(!check()){
            del(p[l++]);
        }
        f[r]=l;
    }
    scanf("%d",&q);
    while(q--){
        int l,r;
        scanf("%d%d",&l,&r);
        puts(l>=f[r]?"Yes":"No");
    }
}

int main(){
    int t;
    scanf("%d",&t);
    while(t--){
        sol();
    }
    return 0;
}
