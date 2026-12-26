template<int N>
struct KMP{
    int nex[N];
    vector<int> match(const string &s,const string &p){
        int n=s.size(),m=p.size();
        int i=0,j=nex[0]=-1;
        while(i<m){
            while(j!=-1 && p[i]!=p[j]){
                j=nex[j];
            }
            nex[++i]=++j;
        }
        vector<int> ans;
        j=0;
        for(i=0;i<n;++i){
            while(j!=-1 && s[i]!=p[j]){
                j=nex[j];
            }
            if(++j==m){
                ans.push_back(i+1-m);
                j=nex[j];
            }
        }
        return ans;
    }
};
