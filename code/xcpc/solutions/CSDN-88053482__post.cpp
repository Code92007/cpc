#include<iostream>
#include<cstdio>
#include<cstring>
using namespace std;
const int maxn=1e6+10;
int t,n,k;
int a[maxn];
int mx,res;
inline int rd(){
    int num=0,w=0;char ch=0;
    while(!isdigit(ch)){w|=ch=='-';ch=getchar();}
    while(isdigit(ch)){num=(num<<3)+(num<<1)+(ch^48);ch=getchar();}
    return w? -num: num;
}
int main()
{
    freopen("looking.in","r",stdin);
    t=rd();
    while(t--)
    {
        res=0;
        n=rd(),k=rd();
        for(int i=0;i<n;++i)
        a[i]=rd();
        for(int i=20;i>=0;--i)
        {
            mx=res;
            for(int j=0;j<n;++j)
            {
                if(!(a[j]>>i&1))continue;
                if((a[j]|res)>mx)mx=a[j]|res;
            }
            res=mx;
        }
        printf("%d\n",res);
    }
  return 0;
}
