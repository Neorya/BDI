# Data-Oriented Design and C++

**Autore:** Mike Acton (allora Engine Director presso Insomniac Games)  
**Anno:** 2014  
**Conferenza:** *CppCon: The C++ Conference 2014*, Aurora, Colorado  
**Presentazione / Slide:** `Data-Oriented_Design_and_C++_Mike_Acton_CppCon2014.pptx`

---

## 1. Obiettivo e Tesi Principale
Il keynote di Mike Acton a CppCon 2014 è il manifesto fondativo del Data-Oriented Design moderno. Acton attacca duramente l'astrazione idealistica dell'ingegneria del software tradizionale, sostenendo che *"Software is not about code; software is about data manipulation on specific hardware"*. L'obiettivo primario di uno sviluppatore di sistemi real-time è comprendere l'hardware reale (linee di cache da 64 byte, latenze, branch predictors) e organizzare le strutture dati per assecondarne il funzionamento naturale (*mechanical sympathy*).

---

## 2. Architettura e Concetti Chiave

### 2.1 I Tre Principi Cardinali di Mike Acton
1. **I Dati non sono quello che credi siano:** Il significato semantico di un dato è irrilevante per la macchina; ciò che conta è come è impacchettato, letto e scritto in memoria.
2. **Il Problema di Risolvere il Problema:** Spesso gli sviluppatori creano codice che risolve problemi inesistenti (generalismi, astrazioni polimorfiche premature, interfacce virtuali).
3. **Comprendere l'Hardware Target:**
   - La CPU opera a livello di blocchi da 64 byte (cache lines).
   - I puntatori sono il nemico della cache: dereferenziare un puntatore sparso in memoria equivale a una scommessa con alte probabilità di cache miss.

### 2.2 Tecniche di Riorganizzazione della Memoria
- Sostituzione di `std::shared_ptr` e allocazioni individuali con blocchi contigui e ring buffer.
- Evitare il codice basato su singoli elementi; operare sempre su array di elementi (*Transform arrays of input into arrays of output*).
- Eliminazione di branch condizionali casuali in favore di maschere booleane e calcolo lineare.

---

## 3. Rilevanza e Collegamento con il Progetto VESNAPRO C++ (BDI_AGENT)

1. **Guida Implementativa del Runtime C++:** La progettazione della classe `BeliefBase`, dell'`EventQueue` e dell'`IntentionPool` in *VESNAPRO C++* rispetta i dettami di Acton:
   - Uso di arena allocator e buffer circolari;
   - Evitati puntatori a cascata tra i termini logici;
   - Match statico e lookup vettoriale per ridurre i salti di vtable.
2. **Motivazione del Transpiler:** Traspilando il codice AgentSpeak in C++ statico, evitiamo del tutto l'interprete a oggetti sparsi in memoria (come fa Jason con decine di oggetti Java per singolo termine logico), allineandoci alla visione di calcolo data-oriented di Acton.
