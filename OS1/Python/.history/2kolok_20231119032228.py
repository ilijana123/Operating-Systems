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

#for i in range(len(words)):
   # for j in range(len(words)-1):
      #  if not(words[i].startswith("-")) and  words[j+1].startswith("-"):
           # naredbi[i].extend(words[j+1])
print(len(words))          
                        
#for a in naredbi:
 #   print(a)
#for b in argumenti:
 #   print(b)
                              
#pom1=naredbi
#pom2=argumenti
#for i in range(len(naredbi)):
 #   for j in range(len(naredbi)):
  #      if naredbi[i]==naredbi[j] & argumenti[i]==argumenti[j]:

            




