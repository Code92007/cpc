#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
#include<algorithm>
using namespace std;
typedef long long ll;
int ans,step,dis;
int la,ra,lena,ta;
int lb,rb,lenb,tb;
int cal(int a,int b,int c,int d)
{
	if(min(b,d)<max(a,c))return 0;
	return min(b,d)-max(a,c)+1;
}
int main()
{
	scanf("%d%d%d%d%d%d",&la,&ra,&ta,&lb,&rb,&tb);
	step=__gcd(ta,tb);
	if(la>lb)swap(la,lb),swap(ra,rb),swap(ta,tb);
	dis=lb-la;
	la+=dis/step*step,ra+=dis/step*step;
	ans=max(ans,cal(la,ra,lb,rb));
	la+=step;ra+=step;
	ans=max(ans,cal(la,ra,lb,rb));
	printf("%d\n",ans);
	return 0;
}
