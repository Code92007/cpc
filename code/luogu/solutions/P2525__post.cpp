#include<iostream>
#include<cstdio>
#include<algorithm>
using namespace std;
typedef long long ll;
const int N=10;
int n,a[N],b[N],cnt;
bool ok;
void solve(int x){//[x,n)
	int mx=-1,pos=-1;
	for(int i=x+1;i<n;++i){//<a[x]的最大的 从最小的逆序一位开始调小
		if(a[i]<a[x]){
			if(a[i]>mx){
				mx=a[i];
				pos=i;
			}
		}
	}
	swap(a[pos],a[x]);
	sort(a+x+1,a+n,greater<int>());//后面的降序即可 表示此时的最大
}
int main(){
	scanf("%d",&n);
	for(int i=0;i<n;++i){
		scanf("%d",&a[i]);
	}
	for(int i=n-1;i;--i){
		if(a[i-1]>a[i]){
			solve(i-1);
			for(int j=0;j<n;++j){
				printf("%d%c",a[j]," \n"[j==n-1]);
			}
			ok=1;
			break;
		}
	}
	if(!ok)puts("ERROR");
	return 0;
}
