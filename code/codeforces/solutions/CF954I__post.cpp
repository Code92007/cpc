#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair<int,int> P;
const int N=1<<18,mod=1e5+3;
double PI=acos(-1.0);
struct C{
	double r,i;
	C(){}
	C(double a,double b){r=a,i=b;}
	C operator + (C x){return C(r+x.r,i+x.i);}
	C operator - (C x){return C(r-x.r,i-x.i);}
	C operator * (C x){return C(r*x.r-i*x.i,r*x.i+i*x.r);}
}w[N],A[N],B[N];
int R[N];
void FFT(C a[],int n){
	for (int i=0;i<n;i++)
		if (i<R[i])
			swap(a[i],a[R[i]]);
	for (int t=n>>1,d=1;d<n;d<<=1,t>>=1)
		for (int i=0;i<n;i+=(d<<1))
			for (int j=0;j<d;j++){
				C tmp=w[t*j]*a[i+j+d];
				a[i+j+d]=a[i+j]-tmp;
				a[i+j]=a[i+j]+tmp;
			}
}
void FFT_times(vector <int> &a,vector <int> &b,vector <int> &c){
	int n,d;
	for (int i=0;i<a.size();i++)
		A[i]=C(a[i],0);
	for (int i=0;i<b.size();i++)
		B[i]=C(b[i],0);
	for (n=1,d=0;n<a.size()+b.size()-1;n<<=1,d++);
	for (int i=0;i<n;i++){
		R[i]=(R[i>>1]>>1)|((i&1)<<(d-1));
		w[i]=C(cos(2*PI*i/n),sin(2*PI*i/n));
	}
	for (int i=a.size();i<n;i++)
		A[i]=C(0,0);
	for (int i=b.size();i<n;i++)
		B[i]=C(0,0);
	FFT(A,n),FFT(B,n);
	for (int i=0;i<n;i++)
		A[i]=A[i]*B[i],w[i].i*=-1.0;
	FFT(A,n);
	c.clear();
	for (int i=0;i<=a.size()+b.size()-2;i++)
		c.push_back(((LL)(A[i].r/n+0.5))%mod);
}
vector<int>tmp;
vector<int>ps[6],pt[6];
char s[N],t[N];
int n,m;
int par[N][6],ans[N];
int find(int id,int x){
    return par[id][x]==x?x:par[id][x]=find(id,par[id][x]);
}
int main(){
    scanf("%s%s",s,t);
    int n=strlen(s),m=strlen(t);
    reverse(t,t+m);
    for(int i=0;i<n;++i){
        int v=s[i]-'a';
        for(int j=0;j<6;++j){
            if(j==v)ps[j].push_back(1);
            else ps[j].push_back(0);
        }
    }
    for(int i=0;i<m;++i){
        int v=t[i]-'a';
        for(int j=0;j<6;++j){
            if(j==v)pt[j].push_back(1);
            else pt[j].push_back(0);
        }
    }
    for(int k=0;k<n-m+1;++k){
        for(int j=0;j<6;++j){
            par[k][j]=j;
        }
    }
    for(int i=0;i<6;++i){
        for(int j=0;j<6;++j){
            tmp.clear();
            FFT_times(ps[i],pt[j],tmp);
            for(int k=0;k<n-m+1;++k){
                if(tmp[k+m-1]){
                    int x=find(k,i),y=find(k,j);
                    if(x==y)continue;
                    par[k][y]=x;
                    ans[k]++;
                }
            }
        }
    }
    for(int k=0;k<n-m+1;++k){
        printf("%d%c",ans[k]," \n"[k==n-m]);
    }
	return 0;
}
