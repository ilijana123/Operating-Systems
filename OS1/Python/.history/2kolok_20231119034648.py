import re
import sys

words=[]
naredbi=[]
argumenti=[]
pom=[]
list=[]
if(len(sys.argv)<3):
    print("Ve molam vnesete validni argumenti")
else:
    file1=sys.argv[1]
    file2=sys.argv[2]
    with open(file1,"r") as dat:
        lines=dat.readlines()

    for line in lines:
        sline=line.strip()
        if sline:
            words.extend(sline.split(" "))

for i in range(len(words)):
    if words[i].startswith("-"):
        argumenti.append(words[i])   
    else:
        naredbi.append(words[i])

myset=set(naredbi)
print(len(myset))

novo=set()
print(len(novo))

for i in range(len(words)):
    for j in range(len(myset)):
        if naredbi[i]==myset[j]:
            if argumenti[i].startswith("-"):
                    novo.extend(myset,j)

print(len(novo))

            

            




