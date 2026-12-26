#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int t,n,k;
ll ans;
int main(){
    scanf("%d",&t);
    while(t--){
        scanf("%d%d",&n,&k);
        //枚举最后一位
        ans=1e18;//1e17 9*17=153
        for(int las=0;las<=9;las++){
            //枚举进位9的个数
            //统计最后一位 中间进位9 总共的数位和
            for(int nine=0;nine*9<=(n-las);++nine){
                int add=0,sum=0;//进位的个数
                for(int i=0;i<=k;++i){
                    int now=las+i;
                    if(now>=10)add++;
                    sum+=now%10;
                }
                sum+=nine*9*(k+1-add)+add;//进位的数的贡献 不进位的贡献
                //printf("las:%d nine:%d sum:%d\n",las,nine,sum);
                sum=n-sum;
                if(sum<0 || sum%(k+1))continue;//高位均分k+1份
                sum/=(k+1);
                int mid,pre;//最高位pre
                ll tmp=0;
                if(sum<=8){
                    mid=sum;
                }
                else{
                    mid=8;
                    sum-=mid;
                    pre=sum%9;
                    sum-=pre;
                    tmp=pre;
                    for(int l=1;l<=sum/9;++l){//中间一段不进位的9
                        tmp=tmp*10+9;
                    }
                }
                tmp=tmp*10+mid;//填一个8
                for(int l=1;l<=nine;++l){//后面一段进位的9
                    tmp=tmp*10+9;
                }
                tmp=tmp*10+las;//末位枚举的las
                ans=min(ans,tmp);
            }
        }
        printf("%lld\n",ans==1e18?-1:ans);
    }
    return 0;
}
