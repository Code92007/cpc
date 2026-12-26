#include<bits/stdc++.h>
using namespace std;
const int N=2e3+10;
typedef pair<int,int> P;
int n,l,r,a,b,sg[N],f;
bool vis[N];
set<P>now;
void ask(int x,int y){
    cout<<x<<" "<<y-x+1<<endl;
}
void getsg(int m){
	for(int i=0;i<m;++i)sg[i]=0;
	sg[m]=1;
	for(int i=m+1;i<=n;++i){
		memset(vis,0,sizeof vis);
		for(int j=0;j<=i-m;++j)
		vis[sg[j]^sg[i-m-j]]=1;
		for(int j=0;;++j)
		if(!vis[j]){
			sg[i]=j;
			break;
		}
	}
}
void op1(){
    for(auto &v:now){
        int x=v.first,y=v.second,z=y-x+1;
        f^=sg[z];
        for(int i=0;i<=z-r;++i){
            int L=i,R=z-r-i;
            if(!(f^sg[L]^sg[R])){
                now.erase(P(x,y));
                if(L>=r)now.insert(P(x,x+L-1));
                if(R>=r)now.insert(P(y-R+1,y));
                ask(x+L,y-R);
                f=0;
                return;
            }
        }
        f^=sg[z];
    }
}
void op2(int a,int b){
    for(auto &v:now){
        int x=v.first,y=v.second,z=y-x+1;
        if(x<=a && b<=y){
            f^=sg[z];
            now.erase(P(x,y));
            if(a-x>=r)f^=sg[a-x],now.insert(P(x,a-1));
            if(y-b>=r)f^=sg[y-b],now.insert(P(b+1,y));
            return;
        }
    }
}
int main(){
    cin>>n>>l>>r;
    if(l<r || (l==r && (n-r)%2==0)){
        int z=(n-r)%2==0?r:r-1;
        cout<<"First"<<endl;
        ask((n-z)/2+1,(n-z)/2+z);
        while(cin>>a>>b){
            if(!a && !b)return 0;
            b=a+b-1;
            ask(n+1-b,n+1-a);
        }
    }
    else{
        getsg(r);
        now.insert(P(1,n));
        f=sg[n];
        if(!sg[n])cout<<"Second"<<endl;
        else{
            cout<<"First"<<endl;
            op1();
        }
        while(cin>>a>>b){
            if(!a && !b)return 0;
            b=a+b-1;
            op2(a,b);
            op1();
        }
    }
    return 0;
}
