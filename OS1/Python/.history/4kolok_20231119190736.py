import sys
import re  
def find_word_index(word, word_list):
    try:
        index = word_list.index(word)
        return index
    except ValueError:
        return -1

if len(sys.argv)<3 :
    print("Greska,vnesete 2 datoteki od komandna linja")
else:
    file1=sys.argv[1]
    file2=sys.argv[2]
    with open(file1,'r') as input1:
        with open(file2,'r') as input2:
            words=[]
            input2_sentences=input2.read().split('/n')
            for line in input2_sentences:
                    words_line=line.split(' ')
                    words.extend(words_line)
           # print(words)        
            
            parovi_zborovi=input1.read().split('\n')
            print(parovi_zborovi)
            for line in parovi_zborovi:
                words1and2=line.split(' ')
                first_word=words1and2[0]
                second_word=words1and2[1]
                second_word=re.sub(r'\n',' ',second_word)
                #print(first_word)
                #print(second_word)
                flag1=0
                flag2=0
                for word in words:
                    if word==first_word:
                        flag1=1
                    if word==second_word:
                        flag2=1  
               # print(flag1)          
                #print(flag2)          
                if flag1==1 and flag2==1 :
                        #print('KUR')
                        index1=find_word_index(first_word,words)
                       # print("indeks1:")
                       # print(index1)
                        index2=find_word_index(second_word,words)
                       # print("indeks2:")
                       # print(index2)
                        if(index2>index1):
                            for i in range(index1,index2+1):
                                print(words[i],end=' ')
                            print('\n')