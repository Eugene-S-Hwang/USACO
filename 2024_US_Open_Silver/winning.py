n = int(input())   

st = input()


ps = [[0]* n]
for l in range(1, n+1):
	p = [0] * n
	stack = []
	for i in range(n-l+1):
		while stack and st[i:i+l] < st[stack[-1]:stack[-1]+l]:
			stack.pop()
		if stack:
			p[i] = stack[-1]+1

		stack.append(i)
	ps.append(p)


ss = [[0] * n]
for l in range(1, n+1):

	s = [n-l]*(n-l+1) + [0] * (l-1)
	stack = []
	for i in range(n-l, -1, -1):
		while stack and st[i:i+l] <= st[stack[-1]:stack[-1]+l]:
			stack.pop()
		if stack:
			s[i] = stack[-1]-1

		stack.append(i)
	ss.append(s)

# print(ss)

ans = []
for i in range(n+1):
	ans.append([0]*(n+1))


for l in range(1, n+1):
	for i in range(n-l+1):
		a = ps[l][i]
		b = ss[l][i] + l -1
		bigk = b-i + i-a + 1

		ans[l][l] +=1
		if bigk+1 <=n:
			ans[l][bigk+1] -=1

for l in range(1, n+1):
	for k in range(1, n+1):
		ans[l][k] += ans[l][k-1]

# print(ans)

ansvect = [0] * (n+1)
for i in range(1, n+1):
	for j in range(1, n+1):
		val = ans[i][j]
		ansvect[val] +=1

# print(ansvect[1:])
for i in range(1, n+1):
	print(ansvect[i])