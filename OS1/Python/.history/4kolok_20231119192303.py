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
                # е прв збор
                recenici[zborovi[i]] = zborovi[i+1] if i + 1 < len(zborovi) else ''  # ако нема следен збор, искористи празен стринг
                i += 2
                while i + 1 < len(zborovi) and zborovi[i+1] != heshKlucevi[zborovi[i]]:
                    recenici[zborovi[i]] += ' ' + zborovi[i+1]
                    i += 2
            else:
                i += 1

for k in klucevi:
    if recenici[k] != '':
        print(recenici[k])