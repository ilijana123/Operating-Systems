import re
import sys

words=[]
naredbi=[]
argumenti=[]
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

for word in words:
    print(word)
            #for i in range(len(words)):
             #       if words[i].startswith("-"):
              #          argumenti.append(words[i])
               #     else:
                #        naredbi.append(words[i])
#for a in naredbi:
 #   print(a)
#for b in argumenti:
 #   print(b)
                              
#pom1=naredbi
#pom2=argumenti
#for i in range(len(naredbi)):
 #   for j in range(len(naredbi)):
  #      if naredbi[i]==naredbi[j] & argumenti[i]==argumenti[j]:

            




