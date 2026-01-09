import sys
import re
#kolku valuti se najdeni i kolku se tie
#suma na dolari,na evra itn...
#celosna suma na site vo denari
def extract(dat):
    with open(dat,"r") as f1:
        content=f1.read()
        currencies=re.findall(r'\$ \d+\.\d+',sodrzina)
    
for dat in sys.argv[1:]:
    extract(dat)