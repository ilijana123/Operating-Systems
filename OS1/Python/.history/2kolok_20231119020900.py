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
for a in naredbi:
    print(a)
for b in argumenti:
    print(b)  
for argument in argumenti:
    if(len(argument)==0):
        argumenti.remove(naredba)
for k in argumenti:
    print(k)
                
#pom1=naredbi
#pom2=argumenti
#for i in range(len(naredbi)):
 #   for j in range(len(naredbi)):
  #      if naredbi[i]==naredbi[j] & argumenti[i]==argumenti[j]:

            




