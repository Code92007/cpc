#include<bits/stdc++.h>
using namespace std;
const int N=2e5+10;
int n,cur,a[N],b[N],pos[N];
int main(){
	scanf("%d",&n);
	for(int i=1;i<=n;++i){
		scanf("%d",&a[i]);
		pos[a[i]]=i;
	}
	for(int i=1;i<=n;++i){
		scanf("%d",&b[i]);
	}
	puts("YES");
	cur=b[1];
	for(int i=2;i<=n;++i){
		printf("%d %d\n",cur,b[i]);
		if(pos[b[i]]<pos[cur]){
			cur=b[i];
		}
	}
	return 0;
}
