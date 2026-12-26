#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;
const int N=2e3+10;
int n,mn=1,rk[N],a[N];
string s;
bool ask(int i,int j,int k){
    cout<<"? "<<i<<" "<<j<<" "<<k<<endl;
    cin>>s;
    return s[0]=='Y';
}
int main(){
    cin>>n;
    for(int i=1;i<=n;++i){
        //2*pi<=mn,mn=pi
        rk[i]=i;
        if(!ask(i,i,mn)){
            mn=i;
        }
    }
    stable_sort(rk+1,rk+n+1,[&](int x,int y){
        return !ask(mn,x,y);
    });
    for(int i=1;i<=n;++i){
        a[rk[i]]=i;
    }
    cout<<"!";
    for(int i=1;i<=n;++i){
        cout<<" "<<a[i];
    }
    cout<<endl;
    return 0;
}
