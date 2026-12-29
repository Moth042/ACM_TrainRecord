t=int(input())
for _ in range(t):
    a,d,l,r,k=map(int,input().split())
    if a>=l and a<=r:
        a=r+1
    for i in range(k-1):
        a=a+d
        if a>=l and a<=r:
            a=r+1
    print(a)