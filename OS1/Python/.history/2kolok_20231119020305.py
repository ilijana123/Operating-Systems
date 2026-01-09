import re
import sys
file1=sys.argv[1]
file2=sys.argv[2]
words=[]
naredbi=[]
argumenti=[]
if(len(sys.argv)<3):
    print("Ve molam vnesete validni argumenti")
else:
    with open(file1,"r") as dat:
        lines=dat.readlines()
        for line in lines:
            words=line.split(" ")
            for i in range(len(words)):
                for j in range(i):
                    if words[j+1].startswith("-"):
                        naredbi.append(words[j])
                        argumenti.append(words[j+1])
                    else:
                        break
for naredba in naredbi:
    naredbi[i]=naredbi[i].join(' ').split(' ')
#argumenti=argumenti.join(' ').split(' ')
for a in naredbi:
    print(a)
for b in argumenti:
    print(b)                
#pom1=naredbi
#pom2=argumenti
#for i in range(len(naredbi)):
 #   for j in range(len(naredbi)):
  #      if naredbi[i]==naredbi[j] & argumenti[i]==argumenti[j]:

            




