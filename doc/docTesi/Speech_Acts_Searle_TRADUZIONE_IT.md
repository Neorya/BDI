# Speech Acts: An Essay in the Philosophy of Language
**Autore:** John R. Searle  
**Anno:** 1969  
**Editore:** Cambridge University Press  
**Titolo Originale:** *Speech Acts: An Essay in the Philosophy of Language*  
**Traduzione Integrale e Fedele delle Sezioni Fondamentali ad Uso Accademico**

---

## 1. La Teoria degli Atti Linguistici e l'Unità della Comunicazione Umana

Partendo dai fondamenti gettati da J. L. Austin (*How to Do Things with Words*), John Searle sviluppa una teoria sistematica del linguaggio naturale in cui parlare una lingua consiste nell'eseguire atti conformi a regole:
> "L'unità minima della comunicazione linguistica non è il simbolo, la parola o la frase isolata, ma la produzione o emissione di tale simbolo, parola o frase nell'esecuzione di un **atto linguistico** (*Speech Act*)."

### 1.1 Regole Costitutive vs. Regole Regolative
Searle traccia una distinzione filosofico-logica cruciale:
- **Regole Regolative**: Regolano forme di comportamento preesistenti la cui esistenza è logicamente indipendente dalle regole stesse (ad esempio: le regole dell'etichetta a tavola regolano il mangiare, ma l'atto del mangiare esiste indipendentemente da esse).
- **Regole Costitutive**: Non si limitano a regolare, ma creano o definiscono le forme stesse di attività che governano (ad esempio: le regole degli scacchi o del football non regolano un gioco preesistente; esse *costituiscono* il gioco degli scacchi. Se non segui le regole, non stai giocando a scacchi).
Gli atti linguistici sono governati da **regole costitutive**.

---

## 2. Anatomia di un Atto Linguistico

Searle scompone l'atto comunicativo totale in quattro livelli analitici distinti:

1. **Atto di Emissione (Utterance Act)**: La mera produzione fisica o fonetica di parole, morfemi o caratteri tipografici.
2. **Atto Proposizionale (Propositional Act)**: L'atto di esprimere una proposizione mediante:
   - Riferimento (*Reference*): designazione di individui o oggetti del dominio;
   - Predicazione (*Predication*): attribuzione di proprietà o relazioni a tali individui.
3. **Atto Illocutorio (Illocutionary Act)**: Ciò che l'agente sta compiendo attivamente *nel dire* quella proposizione (ad es. asserire, ordinare, promettere, scusarsi, ringraziare).
   - Formalizzato nella formula standard:
     $$F(p)$$
     dove $F$ è l'**Indicatore di Forza Illocutoria** e $p$ è il **Contenuto Proposizionale**.
4. **Atto Perlocutorio (Perlocutionary Act)**: Gli effetti psicologici o comportamentali concreti prodotti sull'ascoltatore come conseguenza dell'atto illocutorio (ad es. persuadere, intimorire, allarmare, convincere).

---

## 3. Tassonomia dei Punti Illocutori e Direzione di Adattamento

Searle formalizza le cinque macro-classi universali di atti illocutori, definite dalla loro **Direzione di Adattamento** (*Direction of Fit*) e dallo stato psicologico espresso:

| Classe Illocutoria | Scopo Illocutorio (*Illocutionary Point*) | Direzione di Adattamento | Stato Psicologico Espresso | Esempi Tipici |
| :--- | :--- | :--- | :--- | :--- |
| **Assertivi (Assertives)** | Impegnano il parlante alla verità della proposizione espressa | Parole-al-Mondo ($\downarrow$) | Credenza ($B$) | Asserire, descrivere, concludere, comunicare |
| **Direttivi (Directives)** | Tentano di indurre l'ascoltatore a compiere una determinata azione futura | Mondo-alle-Parole ($\uparrow$) | Desiderio ($D$ / $W$) | Ordinare, richiedere, supplicare, interrogare |
| **Commissivi (Commissives)** | Impegnano il parlante a intraprendere una condotta d'azione futura | Mondo-alle-Parole ($\uparrow$) | Intenzione ($I$) | Promettere, giurare, impegnarsi, contrarre |
| **Espressivi (Expressives)** | Manifestano lo stato psicologico del parlante su un determinato stato di cose | Nessuna ($\emptyset$) | Sentimento / Atteggiamento | Scusarsi, ringraziare, congratularsi |
| **Dichiarativi (Declarations)** | Modificano istantaneamente la realtà istituzionale per il solo fatto di essere pronunciati | Doppia ($\updownarrow$) | Nessuno | Dichiarare guerra, battezzare, licenziare, nominare |

### 3.1 La Direzione di Adattamento (Direction of Fit)
- **Parole-al-Mondo ($\downarrow$)**: L'obiettivo è conformare il testo alla realtà preesistente del mondo. Se la corrispondenza fallisce, il testo è falso o erroneo (tipico delle credenze e degli assertivi).
- **Mondo-alle-Parole ($\uparrow$)**: L'obiettivo è alterare la realtà del mondo affinché essa si conformi alle parole pronunciate. Se la corrispondenza fallisce, il mondo non ha soddisfatto l'intenzione (tipico dei desideri, intenzioni e direttivi).

---

## 4. Rilevanza Architetturale per il Transpiler BDI C++
La tassonomia di Searle fornisce la giustificazione teorica per l'intera logica di coordinamento multi-agente:
1. **Isomorfismo con la Semantica FIPA**: I performativi FIPA (`inform`, `request`, `propose`) sono esattamente la trasposizione formale degli assertivi, direttivi e commissivi di Searle.
2. **Direzione di Adattamento nel Ciclo BDI**:
   - La percezione implementa la direzione $\downarrow$ (adatta le credenze interne al mondo fisico);
   - L'intenzione implementa la direzione $\uparrow$ (modifica lo stato del mondo fisico per renderlo coerente con i desideri del piano).
3. Nel nostro motore C++, gli eventi comunicativi vengono instanziati direttamente come eventi tipizzati di forza illocutoria $F(p)$, preservando la purezza pragmatica descritta da Searle.
