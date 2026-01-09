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
                for j in range(i+1):
                    if words[j].startswith("-"):
                        naredbi.append(words[i])
                        argumenti.append(words[i+1])
                    else:
                        break
for i in naredbi:
    print(i)
for j in argumenti:
    print(j)                
#pom1=naredbi
#pom2=argumenti
#for i in range(len(naredbi)):
 #   for j in range(len(naredbi)):
  #      if naredbi[i]==naredbi[j] & argumenti[i]==argumenti[j]:

            




