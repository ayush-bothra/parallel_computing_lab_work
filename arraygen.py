import random 

array=[random.randint(0,10) for i in range(100)]

with open("arrfile2.txt", "w") as f:
    f.write(' '.join(map(str, array)))