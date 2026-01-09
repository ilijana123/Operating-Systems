import re
import sys

words = []
naredbi = {}
argumenti = []

if len(sys.argv) < 3:
    print("Ve molam vnesete validni argumenti")
else:
    file1 = sys.argv[1]
    file2 = sys.argv[2]

    with open(file1, "r") as dat:
        lines = dat.readlines()

    for line in lines:
        sline = line.strip()
        if sline:
            words.extend(sline.split(" "))

    for i in range(len(words)):
        if words[i].startswith("-"):
            argumenti.append(words[i])
        else:
            command = words[i]
            if command not in naredbi:
                naredbi[command] = []
            naredbi[command].extend(argumenti)
    
    # Move the printing loop outside of the word processing loop
    for command, arguments in naredbi.items():
        print(f"{command} {' '.join(arguments)}")
