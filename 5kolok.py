import re
import sys

#!/python3/py
#kolku valuti sme nasle i koi bile tie.
#sumata na sekoi od valutite, $ 12.242 + $ 3.35421 -> suma, suma na rp
#sumata celosna na site VO DENARI

sumdollars=0
list = ['$','$','CHF','evro']

def extract(file_name):
    # list = ['$','kn','kr']
    global sumdollars
    with open(file_name, 'r') as file:
        sodrzina = file.read()
        currencies = re.findall(r'\$ \d+\.\d+|CHF \d+\.\d+',sodrzina)

        for curr in currencies:
            if str(curr).__contains__("$"):
                sumdollars+=float(str(curr).split(" ")[1])
            #dopraj te za doma za site drugi currencies
        print(currencies)
        #$ 12.23 $ 2314.43 CHF 34234.43 za doma
        #evro 34.423

if __name__ == "__main__":
    for file_name in sys.argv[1:]:
        extract(file_name)

    denari =0
    denari = denari + sumdollars*55.4
    # denari = denari + chfsuma * 20.34
    print(denari)