#!/bin/python
import sys

imenik = {}
imenik2 = {}
imenik3 = {}

if len(sys.argv) < 2:
    print("Premalku argumenti\n")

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
for i in range(2, N - 1, 2):  # Adjusted loop range
    naredba = sys.argv[i]
    if naredba == "1":
        broj = sys.argv[i + 1]
        if broj in imenik:
            print(imenik[broj])
        else:
            print("Telefonskiot br ne postoi")
    elif naredba == "2":
        ime_prezime = sys.argv[i + 1]
        if ime_prezime in imenik2:
            print(imenik2[ime_prezime])
        else:
            print("Ime i prezime ne postoat")
    elif naredba == "3":
        for broj, ime_prezime in imenik.items():
            print(f"{broj} {ime_prezime}")
    else:
        break