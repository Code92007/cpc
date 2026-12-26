#include<bits/stdc++.h>
using namespace std;
const int MAXN=20005;
struct Point
{
    int x,y;
    explicit Point(int _x=0,int _y=0):x(_x),y(_y) {}
    Point operator - (const Point& t)const
    {
        return Point(x-t.x,y-t.y);
    }
    int operator * (const Point& t)const
    {
        return x*t.y-y*t.x;
    }
    bool operator < (const Point& t)const
    {
        return x==t.x ? y<t.y : x<t.x;
    }
} p[MAXN];
int col[MAXN],res[MAXN];
void solve(vector<int> cur)
{
    if(cur.empty())return;
    if(col[cur.front()]==col[cur.back()]) // 一个最左一个最右 肯定都在凸包上 一定可以找到sum=0的分界线
    {
        vector<int> lef,rig;
        int now=0,flag=0;
        for(auto u : cur)
        {
            if(!flag)lef.push_back(u);
            else rig.push_back(u);
            now+=(col[u]==col[cur.front()] ? 1 : -1);
            flag|=(now==0);
        }
        solve(lef),solve(rig);
        return;
    }
    vector<int> stk;
    for(auto u : cur)
    {
        while(stk.size()>1 && (p[u]-p[stk.back()])*(p[stk.back()]-p[stk[stk.size()-2]])>=0)
            stk.pop_back();
        stk.push_back(u);
    }
    for(size_t i=0; i+1<stk.size(); i++) // 最左和最右异色 求凸包后 一定可以找到颜色不同的两个相邻点
        if(col[stk[i]]!=col[stk[i+1]])
        {
            res[stk[i]]=stk[i+1];
            res[stk[i+1]]=stk[i];
            cur.erase(find(cur.begin(),cur.end(),stk[i]));
            cur.erase(find(cur.begin(),cur.end(),stk[i+1]));
            break;
        }
    solve(cur);
}
int main()
{
    int n;
    scanf("%d",&n);
    for(int i=1; i<=n; i++)
        scanf("%d%d",&p[i].x,&p[i].y),col[i]=0;
    for(int i=n+1; i<=2*n; i++)
        scanf("%d%d",&p[i].x,&p[i].y),col[i]=1;
    vector<int> cur(2*n);
    iota(cur.begin(),cur.end(),1);
    sort(cur.begin(),cur.end(),[](int x,int y)
    {
        return p[x]<p[y];
    });
    solve(cur);
    for(int i=1; i<=n; i++)
        printf("%d\n",res[i]-n);
    return 0;
}
