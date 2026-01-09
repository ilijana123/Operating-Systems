#!/bin/bash
import re
import sys
N=len(sys.argv)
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
            ime_prezime = sys.argv[i + 1]
            if ime_prezime in imenik2:  # Corrected this line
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