#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const double pi = acos(-1);
const double eps=1e-9;
const int MAX = 100 + 10;
const int inf = 1e9 + 7;

typedef struct {
	double x, y, z, r;
}Point;

Point a;
Point s;

//两点之间距离
double dis(Point p, Point q) {
	double ans = sqrt((p.x - q.x)*(p.x - q.x) + (p.y - q.y)*(p.y - q.y) + (p.z - q.z)*(p.z - q.z));
	return ans;
}
double calV(Point p)
{
	return (4.0/3)*pi*(p.r*p.r*p.r);
}
int main()
{
		scanf("%lf%lf%lf%lf", &a.x, &a.y, &a.z, &a.r);
		scanf("%lf%lf%lf%lf", &s.x, &s.y, &s.z, &s.r);
		if(s.r<a.r)swap(a,s);
		double ans = 0;
		double d = dis(s, a);
		if(d>=a.r+s.r+eps)ans=0;
		else if (d + a.r <= s.r)ans += calV(a);
		else if(d + s.r <= a.r)ans+=calV(s);
		else if(fabs(s.r-a.r)<=d+eps&&d<=a.r+s.r+eps)
		{
				double co = (s.r*s.r + d * d - a.r*a.r) / (2.0*d*s.r);
				double h = s.r*(1 - co);
				ans += pi*h*h*(s.r-h/3.0);
				co = (a.r*a.r + d * d - s.r*s.r) / (2.0*d*a.r);
				h = a.r*(1 - co);
				ans += pi*h*h*(a.r-h/3.0);
		}
		printf("%.7lf\n", calV(a)+calV(s)-ans);
		return 0;
}
