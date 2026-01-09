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
            if word in hash.values():
                sentence.append(word)
                break
            elif sentence:
                sentence.append(word)
        if sentence:
            if i < len(lines) - 1 and not lines[i + 1].strip():  # print space if the next line is not empty
                print(end=' ')
            print(' '.join(sentence), end=' ')