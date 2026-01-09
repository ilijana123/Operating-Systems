import re
import sys

if __name__ == '__main__':
    # Проверка на бројот на аргументи од командната линија
    if len(sys.argv) < 3:
        print("Потребни се најмногу 2 аргументи: python скрипта.py Дат1.txt Дат2.txt")
        sys.exit(1)

    # Земи ги имињата на датотеките од аргументите
    dat1 = sys.argv[1]
    dat2 = sys.argv[2]

    # Читање на паровите од првата датотека
    with open(dat1, 'r') as file1:
        pairs = [line.strip().split() for line in file1]
        print(pairs)
    # Читање на текстот од втората датотека
    with open(dat2, 'r') as file2:
        text = file2.read()

        #3 pati kje vrti programata za sekoj pair
    for i in range(0,len(pairs)):
        sentence = re.findall(fr'{pairs[i][0]}.*{pairs[i][1]}',text)
        print(sentence)