"""Build the printable snippets both in isolation and as a single C++17 unit."""
import json
import os
from pathlib import Path
import random
import shutil
import subprocess
import tempfile


DIR = Path(__file__).resolve().parents[1] / 'templates'
HEADER = '#include<bits/stdc++.h>\nusing namespace std;\ntypedef long long ll;\n'
TESTS = r'''
#include<cassert>
mt19937 rng(20261227);
int rnd(int a,int b){
    return a+rng()%(b-a+1);
}

void arrays(){
    DSU<66> d;
    BIT<66> t;
    Prefix<66> p;
    Ranks<66> r;
    RMQ<66> q;
    segtree<66> st;
    ll a[66];
    int b[66],c[66];
    for(int z=0;z<120;++z){
        int n=rnd(1,65);
        d.init(n);
        t.init(n);
        for(int i=1;i<=n;++i){
            b[i]=a[i]=rnd(-25,25);
            c[i]=i;
        }
        p.init(a,n);
        r.init(a,n);
        q.init(b,n);
        st.build(1,1,n,a);
        for(int i=1;i<=n;++i){
            assert(r.b[r.id(a[i])]==a[i]);
        }
        for(int i=2;i<=r.m;++i){
            assert(r.b[i]>r.b[i-1]);
        }
        int f[66]={};
        for(int it=0;it<120;++it){
            int u=rnd(1,n),v=rnd(1,n);
            int l=min(u,v),h=max(u,v);
            assert(q.query(l,h)==*min_element(b+l,b+h+1));
            assert(p.sum(l,h)==accumulate(b+l,b+h+1,0ll));
            int x=c[u],y=c[v];
            assert(d.merge(u,v)==(x!=y));
            int size=0;
            for(int i=1;i<=n;++i){
                if(c[i]==y)c[i]=x;
                size+=c[i]==x;
            }
            assert(d.sz[d.find(u)]==size);
            int w=rnd(-20,20);
            if(it&1){
                st.update(1,l,h,w);
                for(int i=l;i<=h;++i)a[i]+=w;
            }
            assert(st.query(1,l,h)==accumulate(a+l,a+h+1,0ll));
            w=rnd(0,6);
            f[u]+=w;
            t.add(u,w);
            assert(t.sum(v)==accumulate(f+1,f+v+1,0ll));
            int sum=accumulate(f+1,f+n+1,0);
            if(sum){
                int k=rnd(1,sum),i=1;
                int res=t.kth(k);
                while(k>f[i])k-=f[i++];
                assert(res==i);
            }
        }
    }
}

void xors(){
    Basis b;
    Trie<3200> t;
    for(int z=0;z<150;++z){
        t.init();
        b.init();
        set<ll> s={0};
        vector<int> a;
        for(int i=0;i<80;++i){
            int v=rnd(0,1023);
            if(i<12){
                ll x=(i==0?1ll<<62:0)+v;
                bool add=!s.count(x);
                assert(b.insert(x)==add);
                vector<ll> old(s.begin(),s.end());
                for(ll y:old)s.insert(x^y);
                ll best=0;
                for(ll y:s)best=max(best,y^v);
                assert(b.query(v)==best);
            }
            if(a.size()>1 && rnd(0,2)==1){
                int k=rnd(0,a.size()-1);
                t.add(a[k],-1);
                a.erase(a.begin()+k);
            }
            else{
                if(i==0)v=INT_MAX;
                t.add(v);
                a.push_back(v);
            }
            int x=rnd(0,1023),ans=0;
            for(int y:a)ans=max(ans,x^y);
            assert(t.query(x)==ans);
        }
    }
}

void numbers(){
    Comb<110,101> c;
    Sieve<501> s;
    for(int n=100;n>=0;--n){
        c.init(n);
        int f[110]={1};
        for(int i=1;i<=n;++i){
            for(int j=i;j>=1;--j)f[j]=(f[j]+f[j-1])%101;
        }
        for(int i=0;i<=n;++i)assert(c.C(n,i)==f[i]);
        assert(!c.C(n,-1) && !c.C(n,n+1));
        for(int m=2;m<60;++m){
            int x=rnd(0,m-1),v=1;
            for(int i=0;i<n;++i)v=v*x%m;
            assert(modpow(x,n,m)==v);
        }
    }
    for(int n:{1,500,30,147,1,499}){
        s.init(n);
        int cnt=0;
        for(int x=1;x<=n;++x){
            int phi=0,mu=0;
            for(int d=1;d<=x;++d){
                phi+=gcd(x,d)==1;
                if(x%d==0)mu+=s.mu[d];
            }
            assert(s.phi[x]==phi && mu==(x==1));
            if(x>=2 && phi==x-1)assert(s.pr[cnt++]==x);
        }
        assert(s.cnt==cnt);
    }
    for(int n=0;n<=500;++n){
        ll sum=0;
        for(int d=1;d<=n;++d)sum+=n/d;
        assert(divsum(n)==sum);
    }
}

void graphs(){
    const int M=9;
    Dijkstra<M> d;
    Bipartite<M> c;
    Topo<M> g;
    Kruskal<M> k;
    for(int z=0;z<200;++z){
        int n=rnd(1,M-1);
        d.init(n);
        c.init(n);
        g.init(n);
        k.e.clear();
        ll a[M][M],b[M][M],mn[M];
        bool r[M][M]={};
        memset(a,0x3f,sizeof a);
        memset(b,0x3f,sizeof b);
        memset(mn,0x3f,sizeof mn);
        for(int i=1;i<=n;++i)a[i][i]=0;
        int m=rnd(0,n*n);
        for(int i=0;i<m;++i){
            int u=rnd(1,n),v=rnd(1,n),w=rnd(0,50);
            d.add(u,v,w);
            a[u][v]=min(a[u][v],(ll)w);
            g.e[u].push_back(v);
            r[u][v]=true;
            c.add(u,v);
            w-=20;
            k.e.push_back({u,v,w});
            b[v][u]=b[u][v]=min(b[u][v],(ll)w);
        }
        for(int l=1;l<=n;++l){
            for(int u=1;u<=n;++u){
                for(int v=1;v<=n;++v){
                    a[u][v]=min(a[u][v],a[u][l]+a[l][v]);
                    r[u][v]|=r[u][l] && r[l][v];
                }
            }
        }
        bool dag=true;
        for(int u=1;u<=n;++u){
            dag&=!r[u][u];
            d.run(u);
            for(int v=1;v<=n;++v)assert(d.dis[v]==a[u][v]);
        }
        assert(g.run()==dag && g.run()==dag);
        if(dag){
            int ord[M];
            for(int i=0;i<n;++i)ord[g.q[i]]=i;
            for(int u=1;u<=n;++u){
                for(int v:g.e[u])assert(ord[u]<ord[v]);
            }
        }
        bool ok=false;
        for(int s=0;s<(1<<n);++s){
            bool good=true;
            for(auto &e:k.e){
                if(!(((s>>(e.u-1))^(s>>(e.v-1)))&1))good=false;
            }
            ok|=good;
        }
        assert(c.run()==ok);
        if(ok){
            for(auto &e:k.e)assert(c.col[e.u]!=c.col[e.v]);
        }
        bool used[M]={};
        int comp=0;
        ll ans=0;
        for(int i=1;i<=n;++i){
            int u=0;
            for(int v=1;v<=n;++v){
                if(!used[v] && (!u || mn[v]<mn[u]))u=v;
            }
            used[u]=true;
            if(mn[u]==d.INF)++comp;
            else ans+=mn[u];
            for(int v=1;v<=n;++v)mn[v]=min(mn[v],b[u][v]);
        }
        assert(k.run(n)==(comp==1) && k.ans==ans);
    }
}

void flows(){
    flow<10,200> f;
    MCMF<10,200> g;
    for(int z=0;z<180;++z){
        int n=rnd(2,7);
        f.init();
        int a[10][10]={};
        for(int i=1;i<=n;++i){
            for(int j=1;j<=n;++j){
                if(i==j)continue;
                a[i][j]=rnd(0,6);
                f.add2(i,j,a[i][j]);
            }
        }
        int ans=INT_MAX;
        for(int s=1;s<(1<<(n-1));s+=2){
            int w=0;
            for(int u=1;u<=n;++u){
                for(int v=1;v<=n;++v){
                    if((s>>(u-1)&1) && !(s>>(v-1)&1))w+=a[u][v];
                }
            }
            ans=min(ans,w);
        }
        assert(f.Dinic(1,n)==ans && f.Dinic(1,n)==0);
        n=rnd(1,4);
        g.init();
        int t=2*n+1;
        int p[10];
        for(int i=1;i<=n;++i){
            p[i]=i;
            g.add2(0,i,1,0);
            g.add2(n+i,t,1,0);
            for(int j=1;j<=n;++j){
                a[i][j]=rnd(-10,10);
                g.add2(i,n+j,1,a[i][j]);
            }
        }
        ans=INT_MAX;
        do{
            int w=0;
            for(int i=1;i<=n;++i)w+=a[i][p[i]];
            ans=min(ans,w);
        }while(next_permutation(p+1,p+n+1));
        assert(g.mcmf(0,t,n) && g.ans==ans);
        assert(!g.mcmf(0,t,1));
    }
}

void trees(){
    LCA<70> a;
    HLD<70> b;
    for(int z=0;z<80;++z){
        int n=rnd(1,69),f[70]={};
        a.init(n);
        b.init(n);
        for(int i=2;i<=n;++i){
            f[i]=rnd(1,i-1);
            a.add(i,f[i]);
            b.add(i,f[i]);
        }
        a.build(1);
        b.build(1);
        for(int i=1;i<=n;++i){
            for(int j=1;j<=n;++j){
                vector<int> s,t;
                int u=i,v=j;
                while(u!=v){
                    if(u<v)swap(u,v);
                    s.push_back(b.id[u]);
                    u=f[u];
                }
                assert(a.lca(i,j)==u && b.lca(i,j)==u);
                assert(a.dist(i,j)==(int)s.size());
                bool sub=b.id[j]>=b.id[i] && b.id[j]<b.id[i]+b.sz[i];
                assert(sub==(u==i));
                s.push_back(b.id[u]);
                b.path(i,j,[&](int l,int r){
                    for(int k=l;k<=r;++k)t.push_back(k);
                });
                sort(s.begin(),s.end());
                sort(t.begin(),t.end());
                assert(s==t);
            }
        }
    }
}

void strings(){
    KMP<80> k;
    AC<1600> ac;
    SAM<160> sam;
    Suffix<80> sa;
    for(int z=0;z<200;++z){
        int n=rnd(0,79),m=20,sz=rnd(1,5);
        string s;
        sam.init();
        for(int i=0;i<n;++i){
            s+=char('a'+rnd(0,sz-1));
            sam.add(s.back());
        }
        sa.build(s);
        vector<string> sub;
        for(int i=0;i<n;++i)sub.push_back(s.substr(i));
        sort(sub.begin(),sub.end());
        ll cnt=0;
        for(int i=1;i<=n;++i){
            assert(s.substr(sa.sa[i]-1)==sub[i-1]);
            assert(sa.rk[sa.sa[i]]==i);
            int h=0;
            if(i>1){
                while(h<(int)sub[i-2].size() && sub[i-1][h]==sub[i-2][h])++h;
            }
            assert(sa.ht[i]==h);
            cnt+=sub[i-1].size()-h;
        }
        assert(sam.count()==cnt);
        ac.init();
        int id[20];
        string p[20];
        for(int i=0;i<m;++i){
            int len=rnd(1,10);
            for(int j=0;j<len;++j)p[i]+=char('a'+rnd(0,sz-1));
            id[i]=ac.insert(p[i]);
        }
        ac.build();
        for(int j=0;j<2;++j){
            ac.run(s);
            for(int i=0;i<m;++i){
                vector<int> pos;
                for(int t=0;t<n;++t){
                    if(s.substr(t,p[i].size())==p[i])pos.push_back(t);
                }
                assert(k.match(s,p[i])==pos);
                assert(ac.cnt[id[i]]==(int)pos.size());
            }
            reverse(s.begin(),s.end());
        }
    }
}

void dp(){
    Digit d;
    int cnt=0;
    assert(!d.count(-1));
    for(int i=0;i<10000;++i){
        cnt+=!(i&(i>>1));
        assert(d.count(i)==cnt);
    }
    for(int z=0;z<150;++z){
        CHT h;
        vector<pair<ll,ll>> lines;
        ll k=100,x=-100;
        for(int i=0;i<100;++i){
            k-=rnd(0,3);
            ll b=rnd(-500,500);
            h.add(k,b);
            lines.push_back({k,b});
            x+=rnd(0,5);
            ll best=LLONG_MAX;
            for(auto [a,c]:lines)best=min(best,a*x+c);
            assert(h.query(x)==best);
        }
    }
    MinPlus<5> a,b(true);
    for(int i=0;i<4;++i)a.a[i][i+1]=2*i-3;
    auto c=b*a*a;
    assert(c.a[0][2]==-4 && c.a[1][3]==0 && c.a[2][4]==4);
    assert(c.a[3][0]==a.INF && c.a[0][1]==a.INF);
}

void algebra(){
    const int mod=998244353;
    Matrix<2,mod> a;
    a.a[0][0]=a.a[0][1]=a.a[1][0]=1;
    int x=0,y=1;
    for(int i=0;i<500;++i){
        auto b=a.power(i);
        assert(b.a[0][1]==x && b.a[0][0]==y);
        int t=(x+y)%mod;
        x=y,y=t;
    }
    assert(Poly::mul({},{1}).empty());
    for(int i=0;i<180;++i){
        int n=rnd(1,120),m=rnd(1,120);
        vector<int> a(n),b(m),c(n+m-1);
        for(int &x:a)x=rnd(0,mod-1);
        for(int &x:b)x=rnd(0,mod-1);
        for(int j=0;j<n;++j){
            for(int k=0;k<m;++k){
                c[j+k]=(c[j+k]+1ll*a[j]*b[k])%mod;
            }
        }
        assert(Poly::mul(a,b)==c);
    }
    vector<int> v(Poly::N,mod-1);
    assert(Poly::mul(v,{1})==v);
    for(int &x:v)x=rnd(0,mod-1);
    auto tmp=v;
    Poly::DFT(tmp,Poly::N);
    Poly::IDFT(tmp,Poly::N);
    assert(tmp==v);
}

void geometry(){
    using P=Geo::P;
    assert(Geo::hull({}).empty());
    assert(Geo::hull({{1,1},{1,1}}).size()==1);
    assert(Geo::hull({{1,2},{2,4},{3,6},{4,8}}).size()==2);
    for(int z=0;z<200;++z){
        vector<P> a;
        int n=rnd(1,50);
        for(int i=0;i<n;++i)a.push_back({rnd(-8,8),rnd(-8,8)});
        auto h=Geo::hull(a);
        int m=h.size();
        assert(h.front()==*min_element(a.begin(),a.end()));
        for(int i=0;i<m;++i){
            P p=h[i],q=h[(i+1)%m];
            for(P u:a)assert(Geo::det(p,q,u)>=0);
            if(m>2)assert(Geo::det(p,q,h[(i+2)%m])>0);
        }
    }
}

int main(){
    arrays();
    xors();
    numbers();
    graphs();
    flows();
    trees();
    strings();
    dp();
    algebra();
    geometry();
    puts("Examples, random differential checks and boundary tests passed.");
}
'''


def main():
    compiler = os.environ.get("CXX") or shutil.which("g++-16") or "g++"
    templates = json.loads((DIR / "index.json").read_text())
    files = {p.stem: p.read_text() for p in DIR.glob("*.cpp")}
    assert len(templates) == len(files)
    assert {row["id"] for row in templates} == set(files)
    order = list(files)
    random.Random(7).shuffle(order)
    examples, isolated = [], []
    for i, row in enumerate(templates):
        code = files[row["id"]]
        assert not any(s in code for s in ["#include", "#define", "int main("])
        example = f"void example{i}(){{ {row['example']} }}\n"
        examples.append(example)
        isolated.append(f"namespace Check{i}{{\n{code}\n{example}}}\n")
    with tempfile.TemporaryDirectory() as tmp:
        path = Path(tmp) / 'test.cpp'
        exe = Path(tmp) / 'run'
        args = [compiler, '-std=c++17', '-O2', str(path)]
        # Separate namespaces catch accidental dependencies on another snippet.
        path.write_text(HEADER + ''.join(isolated))
        subprocess.run(args + ['-fsyntax-only'], check=True)
        checks = ''.join(f"    example{i}();\n" for i in range(len(templates)))
        merged = '\n'.join(files[k] for k in order) + '\n' + ''.join(examples)
        body = TESTS.replace('int main(){\n', 'int main(){\n' + checks)
        path.write_text(HEADER + merged + body)
        subprocess.run(args + ['-o', str(exe)], check=True)
        print(f"Compiled {len(templates)} isolated and shuffled C++17 snippets.", flush=True)
        subprocess.run([str(exe)], check=True, timeout=60)


if __name__ == '__main__':
    main()
