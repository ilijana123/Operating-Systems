import re
import sys

if len(sys.argv) < 3:
    print('premalku argumenti')
    sys.exit(1)

heshKlucevi = {}
with open(sys.argv[1]) as dat1:
    for line in dat1:
        temp = line.strip().split(' ')
        heshKlucevi[temp[0]] = temp[1]

klucevi = list(heshKlucevi.keys())
recenici = {k: '' for k in klucevi}  # Поставување на речникот пред циклусот

with open(sys.argv[2]) as dat2:
    for line in dat2:
        zborovi = line.strip().split(' ')
        i = 0
        while i < len(zborovi):
            if zborovi[i] in heshKlucevi:
                # e prv zbor
                current_key = zborovi[i]
                recenici[current_key] = zborovi[i]
                i += 1
                while i < len(zborovi) and zborovi[i] != heshKlucevi[current_key]:
                    recenici[current_key] += ' ' + zborovi[i]
                    i += 1
            else:
                i += 1

for k in klucevi:
    if recenici[k] != '':
        print(recenici[k])