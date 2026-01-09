import sys
import re
#kolku valuti se najdeni i kolku se tie
#suma na dolari,na evra itn...
#celosna suma na site vo denari
def extract(dat):
    with open(dat,"r") as f1:
        content=f1.read()
        printf(content)
    
for dat in sys.argv[1:]:
    extract(dat)