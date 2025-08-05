import random

mat=[[random.randint(0,9) for _ in range(5)] for _ in range(5)]

with open("matfile4.txt", "w") as f:
    for row in mat:
        f.write(' '.join(map(str, row)) + '\n')

