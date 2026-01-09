import re
import sys

if len(sys.argv) < 3:
    print("Nema dovolno argumenti\n")
    sys.exit()

hash = {}
with open(sys.argv[1]) as dat1:
    for line in dat1:
         prv, vtor = line.strip().split(" ")
         hash[prv] = vtor

with open(sys.argv[2]) as dat2:
    lines = dat2.readlines()
    for line in lines:
        words = line.strip().split(" ")
    for i in range(len(words)):
        sentence = []
        if words[i] in hash.keys():
            sentence.append(words[i])
            while words[i+1] not in hash.values():
                sentence.append(words[i+1])
        elif words[i] in hash.values():
            sentence.append(words[i])
            break
        elif words[i] not in hash:
            continue
        print(' '.join(sentence), end=' ')