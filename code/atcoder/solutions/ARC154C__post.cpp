#include<iostream>
#include<vector>
using namespace std;
const int N=5e3+10,mod=998244353;
int T,n,c[N],d[N];
vector<int>a,b;
void calc(int *x,vector<int>&y){
    y.clear();
    int las=-1;
    for(int i=0;i<n;++i){
        cin>>x[i];
        if(x[i]!=las)y.push_back(x[i]);
        las=x[i];
    }
    if(y.size()>1 && y.back()==y[0])y.pop_back();
}
bool solve(){
    int sa=a.size(),sb=b.size();
    if(sb==n)return a==b;
    for(int i=0;i<sa;++i){
        int cur=0;
        for(int j=0;j<sa;++j){
            if(b[cur]==a[(i+j)%sa])cur++;
            if(cur==sb)return 1;
        }
    }
    return 0;
}
int main(){
    cin>>T;
    while(T--){
        cin>>n;
        calc(c,a);calc(d,b);
        cout<<(solve()?"Yes":"No")<<endl;
    }
    return 0;
}
/*
2
4
1 1 2 3
2 3 3 3
6
1 1 1 2 1 3
1 3 2 2 2 2
*/
