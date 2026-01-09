import re
import sys

words=[]
naredbi={}
argumenti=[]
if(len(sys.argv)<3):
    print("Ve molam vnesete validni argumenti")
else:
    file1=sys.argv[1]
    file2=sys.argv[2]
def dodadi_naredba(naredba,argumenti):
    if naredba not in naredbi:
         naredbi[naredba]=argumenti
    else:
        naredbi[naredba].extend(argumenti)
with open(file1,"r") as dat:
    for line in dat:
        parts=line.strip().split(" ")
        if parts:
            naredba=parts[0]
            argumenti=parts[1: ]
            dodadi_naredba(naredba,argumenti)
with open(file2,"r") as dat2:
    for line in dat2:
        parts=line.strip().split()
        if parts:
            naredba=parts[0]
            argumenti=parts[1]
            if naredba in naredbi:
                dodadi_naredba(naredba,argumenti)
for naredba,argumenti in naredbi.items():
    print(f"{naredba} {' '.join(argumenti)}")