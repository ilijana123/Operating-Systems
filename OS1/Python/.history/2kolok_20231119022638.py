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
                    if not(words[i].startswith("-")):
                        naredbi.append(words[i])
                    else:
                        argumenti.append(words[i])
for a in naredbi:
    print(a)
for b in argumenti:
    print(b)
                              
#pom1=naredbi
#pom2=argumenti
#for i in range(len(naredbi)):
 #   for j in range(len(naredbi)):
  #      if naredbi[i]==naredbi[j] & argumenti[i]==argumenti[j]:

            




