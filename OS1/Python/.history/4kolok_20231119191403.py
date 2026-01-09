import sys

if len(sys.argv) < 3:
    print('premalku argumenti')
    sys.exit(1)

hesh = {}
with open(sys.argv[1]) as dat1:
    for line in dat1:
        temp = line.strip().split(' ')
        hesh[temp[0]] = temp[1]

klucevi = list(hesh.keys())
vrednosti = list(hesh.values())
recenici = {k: '' for k in klucevi}

with open(sys.argv[2]) as dat2:
    for line in dat2:
        zborovi = line.strip().split(' ')
        i = 0
        while i < len(zborovi):
            if zborovi[i] in klucevi:
                current_key = zborovi[i]
                recenici[current_key] = zborovi[i]
                if zborovi[i+1] in klucevi:
                    pom=zborovi[i]
                    j=i+1
                i += 1
                while i < len(zborovi):
                    recenici[current_key] += ' ' + zborovi[i]
                    if zborovi[i] == hesh[current_key]:
                        recenici[current_key]+=' '+zborovi[i]
                        while j < len(zborovi):
                            recenici[current_key] += ' ' + zborovi[j]
                            if zborovi[j] == hesh[current_key]:
                                recenici[current_key]+=' '+zborovi[j]
                            else:
                                j += 1 
                    else:
                        i += 1
                
            else:
                i += 1

for k in klucevi:
    if recenici[k] != '':
        print(recenici[k], end=' ')