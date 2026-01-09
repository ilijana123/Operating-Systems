import re
import sys
file1=sys.argv[1]
file2=sys.argv[2]
words=[]
if(len(sys.argv)<3):
    print("Ve molam vnesete validni argumenti")
else:
    with open(file1,"r") as dat:
        lines=dat.readLines()
        for line in lines:
            words=lines.split("")
for word in words:
    print(word)



