#include<bits/stdc++.h>
using namespace std;
const int N = 1e6 + 10;

char t[N], s[N << 1], vis[N];
int d[N << 1], fa[N][20], node[N << 1], nex[N][26], cnt = 1, xorsum[N];
// 1 : empty string    0 : -1 srtring
inline int nextnode(int x, char c) {
    if(nex[x][c - 'a']) return nex[x][c - 'a'];
    else {
        nex[x][c - 'a'] = ++cnt; fa[cnt][0] = x;
        for(int i = 1; i < 20; i++)
            fa[cnt][i] = fa[fa[cnt][i - 1]][i - 1];
        return cnt;
    }
}
inline int getnode(char c) {
    if(c == '*') return 1;
    else return nextnode(0, c);
}
inline int getnode(int mid, int di) {
    // cout << "getnode " << mid << ' ' << d[mid] << ' ' << di << endl;
    if(d[mid] == di) return node[mid];
    int ret = node[mid];
    for(int i = 19, t = (d[mid] - di) / 2; i >= 0; i--)
        if(t & (1 << i)) ret = fa[ret][i];
    return ret;
}

void outnode(int x) {
    printf("%d   fa = %d   xor = %d    ", x, fa[x][0], xorsum[x]);
    for(int i = 0; i < 26 ; i++) {
        if(nex[x][i]) printf("%c,%d  ", i + 'a' , nex[x][i]);

    }
    cout << endl;
}

int main() {
    int T; cin >> T;
    while(T--) {
        int n = 0; scanf("%s", t);
        s[0] = '~', s[1] = '*';
        for(int i = 0; t[i]; i++, n++) {
            s[2 + (i << 1)] = t[i];
            s[3 + (i << 1)] = '*';
        }
        n = n * 2 + 2; s[n] = 0;
        for(int i = 0; i < 20; i++) fa[1][i] = 1;
        for(int i = 1, mid = 0, R = 0, now, td; i < n - 1; i++) {
		    if(i > R) td = 1, now = getnode(s[i]);
		    else td = min(d[mid * 2 - i], R - i + 1), now = getnode(mid * 2 - i, td);
            // cout << endl << i << ' ' << now << ' ' << td << ' ' << d[mid * 2 - i] << endl;
		    while(s[i - td] == s[i + td]) {
                if(s[i - td] != '*') now = nextnode(now, s[i - td]);
                td++;
            }
            // cout << i << ' ' << now << endl;
		    if(i + td > R) mid = i, R = i + td - 1;
            d[i] = td; node[i] = now;
            if(now > 1) {
                xorsum[now] ^= ((i - 2) >> 1);
                // printf("xorsum[%d] ^= %d\n\n", now, (i - 2) / 2);
            }
	    }

        int ans = 0;
        for(int f = cnt; f >= 1; f--){
            xorsum[fa[f][0]] ^= xorsum[f];
            ans=max(ans,xorsum[f]);
        }
        cout << ans << '\n';

        if(T) {
            memset(nex, 0, sizeof(nex));
            memset(fa, 0, sizeof(fa));
            memset(xorsum, 0, sizeof(xorsum));
            cnt = 1, vis[0] = vis[1] = 0;
        }
    }
    return 0;
}
