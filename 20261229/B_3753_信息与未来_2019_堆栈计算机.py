import sys
input = sys.stdin.buffer.readline
n=int(input())
ans=[]
num=[]
def cal(n):
    num.append(n)
    ans.append('1')
    for i in range(n):
        ans.append('dup')
        ans.append('add')
for i in range(31):
    if (n>>i&1)!=0:
        if len(num)==0:
            num.append(i)
            ans.append('1')
            for j in range(i):
                ans.append('dup')
                ans.append('add')
        else:
            x=num[len(num)-1]
            df=i-x
            num.append(i)
            ans.append('dup')
            for j in range(df):
                ans.append('dup')
                ans.append('add')
l=len(num)
for i in range(l-1):
    ans.append('add')
for i in ans:
    print(i)

