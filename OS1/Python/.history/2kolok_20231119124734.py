import sys

naredbi = {}

if len(sys.argv) < 3:
    print("Ve molam vnesete validni argumenti")
    sys.exit(1)

file1 = sys.argv[1]
file2 = sys.argv[2]

def dodadi_naredba(naredba, argumenti):
    argumeniti=['-e']
    if naredba not in naredbi:
        naredbi[naredba] = argumenti
    else:
        naredbi[naredba].extend(argumenti)

with open(file1, "r") as dat1:
    for line in dat1:
        parts = line.strip().split()
        if parts:
            naredba = parts[0]
            argumenti = parts[1:]
            dodadi_naredba(naredba, argumenti)

with open(file2, "r") as dat2:
    for line in dat2:
        parts = line.strip().split()
        if parts:
            naredba = parts[0]
            argumenti = parts[1:]
            if naredba in naredbi:
                dodadi_naredba(naredba, argumenti)

# Печатење на резултатите
for naredba, argumenti in naredbi.items():
    print(f"{naredba} {' '.join(argumenti)}")