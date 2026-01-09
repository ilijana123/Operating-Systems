import sys
import re
if len(sys.argv) < 3:
    print('premalku argumenti')
    sys.exit(1)

heshKlucevi = {}
with open(sys.argv[1]) as dat1:
    for line in dat1:
        temp = line.strip().split(' ')
        heshKlucevi[temp[0]] = temp[1]

klucevi = list(heshKlucevi.keys())
recenici = {k: '' for k in klucevi}

with open(sys.argv[2]) as dat2:
    for line in dat2:
        zborovi = line.strip().split(' ')
        i = 0
        while i < len(zborovi):
            if zborovi[i] in heshKlucevi:
                # e prv zbor
                recenici[zborovi[i]] = zborovi[i]
                i += 1
            else:
                # ne e prv zbor
                for k in klucevi:
                    if recenici[k] != '' and not re.search(heshKlucevi[k], recenici[k]):
                        recenici[k] = f'{recenici[k]} {zborovi[i]}'
                i += 1

for k in klucevi:
    if recenici[k] != '':
        print(recenici[k])