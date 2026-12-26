#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
int n,a[N],b[N],cnt;
priority_queue<int>pa,pb;
int main(){
    scanf("%d",&n);
    for(int i=1;i<=n;++i){
        scanf("%d",&a[i]);
        pa.push(a[i]);
    }
    for(int i=1;i<=n;++i){
        scanf("%d",&b[i]);
        pb.push(b[i]);
    }
    while(!pa.empty()){
        if(pa.top()==pb.top()){
            pa.pop();pb.pop();
        }
        else if(pb.top()>pa.top()){
            if(pb.top()&1){
                puts("-1");
                return 0;
            }
            int x=pb.top();pb.pop();
            pb.push(x>>1);cnt++;
        }
        else if(pa.top()>pb.top()){
            int x=pa.top();pa.pop();
            pa.push(x>>1);cnt++;
        }
    }
    printf("%d\n",cnt);
    return 0;
}
