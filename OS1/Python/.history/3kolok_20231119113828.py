#!/bin/python
import sys

imenik = {}
imenik2 = {}
imenik3 = {}

if len(sys.argv) < 2:
    print("Premalku argumenti\n")
    sys.exit(1)

file_name = sys.argv[1]

with open(file_name, "r") as dat:
    for line in dat:
        parts = line.strip().split(" ")
        broj = parts[1]
        ime_prezime = f"{parts[2]} {parts[3]}"
        imenik[broj] = ime_prezime
        imenik2[ime_prezime] = broj
        imenik3[broj] = ime_prezime

N = len(sys.argv)
i = 2

while i < N:
    naredba = sys.argv[i]
    if naredba == "1":
        if i + 1 < N:
            broj = sys.argv[i + 1]
            if broj in imenik:
                print(imenik[broj])
            else:
                print("Telefonskiot br ne postoi")
        else:
            print("Nema dovolno argumenti za komanda 1")
            sys.exit(1)
    elif naredba == "2":
        if i + 1 < N:
            ime_prezime = sys.argv[i + 1]+" "+sys.argv[i+2]
            if ime_prezime in imenik2:
                print(imenik2[ime_prezime])
            else:
                print("Ime i prezime ne postoat")
        else:
            print("Nema dovolno argumenti za komanda 2")
            sys.exit(1)
    elif naredba == "3":
        for broj, ime_prezime in imenik.items():
            print(f"{broj} {ime_prezime}")
    else:
        break

    i += 2