import re
import sys

naredbi = {}

if len(sys.argv) < 3:
    print('Premalo argumenti')
    sys.exit(1)

with open(sys.argv[1], 'r') as dat1:
    for line in dat1:
        naredba = line.strip()
        if naredba:
            naredbi[naredba] = []

with open(sys.argv[2], 'r') as dat2:
    inNaredba = False
    for line in dat2:
        parts = line.strip().split()
        if parts:
            zbor = parts[0]
            if re.match(r'07[0-9]{7}', zbor):
                pass
            elif zbor in naredbi:
                if inNaredba:
                    naredbi[naredba].extend(parts)
                else:
                    inNaredba = True
                    naredba = zbor
            else:
                inNaredba = False

for naredba, argumenti in naredbi.items():
    print(f"{naredba} {' '.join(argumenti)}")