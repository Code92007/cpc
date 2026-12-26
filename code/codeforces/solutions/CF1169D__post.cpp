#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int maxn=3e5+10;
char s[maxn];
int len;
ll ans;
int main()
{
	scanf("%s",s);
	len=strlen(s);
	int r=len;
	for(int l=len-1;l>=0;--l)
	{
		r=min(r,l+9);
		for(int k=1;l+2*k<r;++k)
		if(s[l]==s[l+k]&&s[l]==s[l+2*k])
		{
		 r=min(r,l+2*k);
		 break;
	    }
		ans+=(len-1)-r+1;
	}
	printf("%I64d\n",ans);
	return 0;
}
