#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
int que1[N],head1,rear1;
int que2[N],head2,rear2;
int n,m,k,a[N],ans,now;
int main()
{
	while(~scanf("%d%d%d",&n,&m,&k))//[m,k]间
	{
		head1=rear1=0;//[head1,rear1)代表实际单调队列里的元素
		//故rear-1是队尾
		head2=rear2=0;
		ans=0;
		now=1;
		for(int i=1;i<=n;++i)
		{
			scanf("%d",&a[i]);
			//不加等号 保留着 万一解更优呢
			while(head1<rear1&&a[que1[rear1-1]]<a[i])rear1--;//最大值单调减
			que1[rear1++]=i;
			while(head2<rear2&&a[que2[rear2-1]]>a[i])rear2--;//最小值单调增
			que2[rear2++]=i;
			//不合法时 先清前面的
			while(head1<rear1&&head2<rear2&&a[que1[head1]]-a[que2[head2]]>k)
			{
				if(que1[head1]<que2[head2])now=que1[head1]+1,head1++;
				else now=que2[head2]+1,head2++;
			}
			//喇叭口 才是滑动窗口[]的最大值和最小值
			if(head1<rear1&&head2<rear2&&a[que1[head1]]-a[que2[head2]]>=m)
			ans=max(ans,i-now+1);
		}
		printf("%d\n",ans);
	}
	return 0;
}
