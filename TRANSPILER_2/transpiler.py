import os 
import sys 
from jinja2 import Template 
from lark import Lark, Transformer 


## prende in input 
def compile_masl(source_path): 


if __name__ == "__main__":
    ## Se il numero di argomenti passati non è di almeno 2
    ## allora stampo un messaggio d'errore e termino 
    ## così l'esecuzione del mio programma, altrimento compilo
    ## il file .masl passato come argomento 
    if len(sys.argv) < 2:
        print("Usage: python transpiler.py <file.asl>")
        sys.exit(1)
    else: 
        compile_masl(sys.argv[1])
