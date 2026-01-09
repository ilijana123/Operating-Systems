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
    for i in range(len(lines)):
        words = lines[i].strip().split(" ")
        sentence = []
        for word in words:
            if word in hash.keys():
                sentence.append(word)
                while word not in hash.values:
                    sentence.append(word)
                if word in hash.values()
                    sentence.append(word)
                    break
            print(' '.join(sentence))