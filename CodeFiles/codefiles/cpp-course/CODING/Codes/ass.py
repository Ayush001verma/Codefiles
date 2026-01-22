r1, c1 = map(int, input().split())
r2, c2 = map(int, input().split())

if c1 != r2:
    print("Matrix multiplication not possible")
    exit()

A = []
B = []
C = [[0 for _ in range(c2)] for _ in range(r1)]

for _ in range(r1):
    A.append(list(map(int, input().split())))

for _ in range(r2):
    B.append(list(map(int, input().split())))

for i in range(r1):
    for j in range(c2):
        for k in range(c1):
            C[i][j] += A[i][k] * B[k][j]

for row in C:
    print(*row)
