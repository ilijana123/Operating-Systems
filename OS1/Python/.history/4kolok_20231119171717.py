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
        sentence = []
        i = 0
        while i < len(words):
            if words[i] in hash.keys():
                sentence.append(words[i])
                i += 1
                while i < len(words):
                    if words[i] not in hash.values():
                        sentence.append(words[i])
                        i += 1
                    else:
                        sentence.append(words[i])
                        i += 1
                        break
                # Печатењето е надвор од внатрешниот while циклус
                print(' '.join(sentence), end=' ')
            i += 1