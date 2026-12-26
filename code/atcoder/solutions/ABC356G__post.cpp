#include<bits/stdc++.h>
#include<iostream>
using namespace std;
typedef long long ll;
typedef long double db;
struct Point
{
    ll x,y;
    int id;
    Point() {}
    Point(ll _x,ll _y):x(_x),y(_y) {}
    Point operator - (const Point& t)const
    {
        return Point(x-t.x,y-t.y);
    }
    ll operator * (const Point& t)const
    {
        return x*t.y-y*t.x;
    }
};
vector<Point> Graham(vector<Point> p)
{
    p.insert(p.begin(),Point(0,0));
    sort(p.begin(),p.end(),[](const Point& lhs,const Point& rhs)
    {
        return lhs.x==rhs.x ? lhs.y<rhs.y : lhs.x<rhs.x;
    });
    for(size_t i=1; i<p.size(); i++)
        p[i].y=max(p[i].y,p[i-1].y);
    p.emplace_back(1000000001,p.back().y);
    vector<Point> res;
    for(auto& t : p)
    {
        while(res.size()>1 && (t-res.back())*(t-res[res.size()-2])<=0)res.pop_back();
        res.push_back(t);
    }
    res.erase(res.begin());
    return res;
}
int main()
{
    int n;
    scanf("%d",&n);
    vector<Point> p(n);
    for(int i=0; i<n; i++)
        scanf("%lld%lld",&p[i].x,&p[i].y);
    p=Graham(p);
    n=p.size();
    int q;
    scanf("%d",&q);
    while(q--)
    {
        Point que;
        scanf("%lld%lld",&que.x,&que.y);
        if(que*p[0]<0)
        {
            printf("-1\n");
            continue;
        }
        int l=0,r=n-2;//l<=r+1
        while(l<r)//>0 =0 <0 或>0 <0渐变
        {
            int m=(l+r+1)/2;
            if(que*p[m]>0)l=m;
            else r=m-1;
        }
        db k1=1.0L*(p[l+1].y-p[l].y)/(p[l+1].x-p[l].x);
        db b1=p[l].y-k1*p[l].x;
        db k2=1.0L*que.y/que.x;
        db x=b1/(k2-k1),y=k2*x;
        printf("%.18Lf\n",que.y/y);
    }
    return 0;
}
