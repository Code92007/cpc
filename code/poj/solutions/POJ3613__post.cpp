#include <iostream>
#include <algorithm>
#include <cstring>
#include <cstdio>
#include <vector>
using namespace std;
typedef long long ll;
const int INF = 0x3f3f3f3f;
typedef vector<int> vec;
typedef vector<vec> mat;
struct edge
{
	int u,v,w;
}e[205];
int id[1005],cnt,a[2005];
mat mul(mat &A, mat &B){
    mat C(A.size(), vec(B[0].size()));
    for(int i=0;i<C.size();++i)
	{
		for(int j=0;j<C[0].size();++j)
		{
		  C[i][j]=INF;
	    }
	}
    for(int i = 0; i < A.size(); i++)
	{
        for(int j = 0; j < B[0].size(); j++)
		{
			for(int k = 0; k < B.size(); k++)
		    {
			   C[i][j]=min(C[i][j],A[i][k]+B[k][j]);
            }
        }
    }
    return C;
}

mat modpow(mat A, ll n){
    mat B(A.size(), vec(A.size()));
    B=A;n--;
    while(n)
	{
        if(n & 1) B = mul(B, A);
        A = mul(A, A);
        n >>= 1;
    }
    return B;
}
int n,t,S,E;
int main()
{
	while(~scanf("%d%d%d%d",&n,&t,&S,&E))
	{
		cnt=0;
		memset(id,0,sizeof(id));
		for(int i=0;i<t;++i)
		{
			scanf("%d%d%d",&e[i].w,&e[i].u,&e[i].v);
		    a[cnt++]=e[i].u;
			a[cnt++]=e[i].v;
		}
		sort(a,a+cnt);
		int num=unique(a,a+cnt)-a;
		for(int i=0;i<num;++i)id[a[i]]=i;
		mat A(num, vec(num));
		for(int i=0;i<num;++i)
		{
			for(int j=0;j<num;++j)
			{
			  A[i][j]=INF;
		    }
		}
		for(int i=0;i<t;++i)
		{
			A[id[e[i].u]][id[e[i].v]]=min(A[id[e[i].u]][id[e[i].v]],e[i].w);
			A[id[e[i].v]][id[e[i].u]]=min(A[id[e[i].v]][id[e[i].u]],e[i].w);
			//printf("A[%d][%d]:%d\n",id[e[i].u],id[e[i].v],e[i].w);
		}
		/*for(int i=0;i<num;++i)
		{
			for(int j=0;j<num;++j)
			printf("A[%d][%d]:%d\n",i,j,A[i][j]);
		}*/
        A = modpow(A, n);
        printf("%d\n",A[id[S]][id[E]]);
    }
    return 0;
}
