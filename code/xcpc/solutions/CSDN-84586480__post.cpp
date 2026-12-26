#include<cstdio>
#include<cstring>
#include<algorithm>
#include<cstdlib>
#include<cmath>
using namespace std;
typedef long long ll;
double a[10];
int main(){
    ll t;
    ll i;
    scanf("%lf%lf%lf%lf",a,a+1,a+2,a+3);
    sort(a,a+4);
    double p=(a[1]+a[2]+a[3]+a[0])/2;
    double s=sqrt((p-a[0])*(p-a[1])*(p-a[2])*(p-a[3]));
    printf("%.6lf\n",s);
}
