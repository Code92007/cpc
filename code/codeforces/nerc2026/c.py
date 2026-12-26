n,m=map(int,input().split())
if n==m:
    s = ['a']*n
    t = ['a']*(n-1)+['b']
elif n>m:
    s = ['a']*(n-1)+['b']
    t = ['a']*m
else:
    s = ['a']*n
    t = ['a']*(m-1)+['b']
print(''.join(s))
print(''.join(t))