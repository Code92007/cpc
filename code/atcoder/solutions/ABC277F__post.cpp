#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int N=2e6+10,INF=0x3f3f3f3f;
int n,m,in[N],tot,id;
P b[N],x[N];
vector<int>e[N];
queue<int>q;
void add(int u,int v){
    e[u].push_back(v);
    in[v]++;
}
int main(){
	scanf("%d%d",&n,&m);
	vector<vector<int>>a(n+1,vector<int>(m+1,0));
    id=m;
	for(int i=0;i<n;++i){
		int c=0,cnt=0,mn=N,mx=0;
		for(int j=0;j<m;++j){
			scanf("%d",&a[i][j]);
			cnt+=(!a[i][j]);
			if(a[i][j]){
				x[c++]=P(a[i][j],j);
				mn=min(mn,a[i][j]);
				mx=max(mx,a[i][j]);
			}
		}
        if(cnt==m)continue;
		b[tot++]=P(mn,mx);
		sort(x,x+c);// 列限制
        int las=-1;
        for(int j=0;j<c;){
            int k=j;
            while(k+1<c && x[k+1].first==x[k].first)k++;
            if(~las)for(int l=j;l<=k;++l)add(las,x[l].second);
            las=id++;
            for(int l=j;l<=k;++l)add(x[l].second,las);
            j=k+1;
        }
	}
    sort(b,b+tot);// 行限制
    for(int i=1;i<tot;++i){
        if(b[i-1].second>b[i].first){
            cout<<"No"<<endl;
            return 0;
        }
    }
    for(int i=0;i<id;++i){
        if(!in[i])q.push(i);
    }
    while(!q.empty()){
        int u=q.front();q.pop();
        id--;
        for(auto &v:e[u]){
            if(!(--in[v])){
                q.push(v);
            }
        }
    }
	cout<<(!id?"Yes":"No")<<endl;
	return 0;
}
