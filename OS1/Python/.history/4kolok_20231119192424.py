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
            if i + 1 < len(zborovi) and zborovi[i] in heshKlucevi and zborovi[i+1] in heshKlucevi:
                # е прв збор
                current_key = zborovi[i]
                recenici[current_key] = zborovi[i+1]
                i += 2
                while i < len(zborovi):
                    if i + 1 < len(zborovi) and zborovi[i+1] in heshKlucevi[current_key]:
                        # продолжи со следниот збор
                        recenici[current_key] += ' ' + zborovi[i+1]
                        i += 2
                    else:
                        # не следи границата, заврши
                        break
            else:
                i += 1

for k in klucevi:
    if recenici[k] != '':
        print(recenici[k])