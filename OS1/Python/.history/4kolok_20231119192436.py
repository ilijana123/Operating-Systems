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
recenici = {k: '' for k in klucevi}

with open(sys.argv[2]) as dat2:
    for line in dat2:
        zborovi = line.strip().split(' ')
        i = 0
        while i < len(zborovi):
            if zborovi[i] in heshKlucevi:
                # e prv zbor
                recenici[zborovi[i]] = zborovi[i+1]  # прескокни го следниот збор (почетокот на делот)
                i += 2
                while i < len(zborovi) and zborovi[i] != heshKlucevi[zborovi[i-2]]:
                    recenici[zborovi[i-2]] += ' ' + zborovi[i]
                    i += 1
                recenici[zborovi[i-2]] += ' ' + zborovi[i]  # додади го крајот на делот
            else:
                i += 1

for k in klucevi:
    if recenici[k] != '':
        print(recenici[k])