s = input()
n = len(s)
ans, mod = 0, 998244353
def ok(x):
    return '0'<=x<='9'
for i in range(n):
    for j in range(i,n):
        if ok(s[i]) and ok(s[j]):
            ans = (ans + eval(s[i:j+1])) % mod
print(ans)
