#!/bin/python
import re
import sys
if(len(sys.argv)<3):
    print("Nema dovolno argumenti\n")
    sys.exit(1)
else:
    hash={}
    with open(sys.argv[1]) as dat1:
        for line in dat1:
            prv,vtor=line.strip().split(" ")
            hash[prv]=vtor
    with open(sys.argv[2]) as dat2:
        for line in dat2:
            words=line.strip().split(" ")
            sentence=[]
            for word in words:
                if word in hash:
                    sentence.append(word)
                    break
                elif sentence:
                    sentence.append(word)
            if sentence:
                print(' '.join(sentence))
