# An Introduction to MultiAgent Systems
**Autore:** Michael Wooldridge  
**Anno:** 2009 (2ª Edizione) / 2002 (1ª Edizione)  
**Editore:** John Wiley & Sons  
**Titolo Originale:** *An Introduction to MultiAgent Systems*  
**Traduzione Integrale e Fedele dei Capitoli Cardine ad Uso Accademico**

---

## 1. Il Concetto di Agente Intelligente e le Sue Proprietà Fondamentali

Un **agente** è un sistema informatico situato in un ambiente, capace di azioni autonome al fine di soddisfare i suoi obiettivi di progetto. Nel Capitolo 2, Wooldridge formalizza le quattro proprietà imprescindibili che distinguono un agente da un generico programma software o da un modulo orientato agli oggetti:

1. **Autonomia**: Capacità di operare senza l'intervento diretto di esseri umani o altri processi, esercitando il controllo sul proprio stato interno e sulle proprie azioni.
2. **Reattività**: Capacità di percepire tempestivamente l'ambiente esterno e di rispondere in modo rapido e adattivo alle variazioni che in esso si verificano.
3. **Proattività**: Capacità di non limitarsi a reagire passivamente agli stimoli ambientali, ma di assumere l'iniziativa orientata a obiettivi (*goal-directed behavior*), perseverando nel loro perseguimento.
4. **Abilità Sociale**: Capacità di interagire, comunicare e cooperare con altri agenti (artificiali o umani) mediante protocolli di alto livello basati su atti linguistici (*Speech Acts*).

---

## 2. Architetture di Ragionamento Pratico e il Modello BDI

Nel Capitolo 4, Wooldridge espone il passaggio teorico dal ragionamento teorico (finalizzato alla determinazione di cosa sia vero) al **ragionamento pratico** (finalizzato alla determinazione di quale azione intraprendere nel mondo fisico):
$$\text{Ragionamento Pratico} = \text{Deliberazione (Cosa raggiungere)} + \text{Pianificazione Means-End (Come raggiungerlo)}$$

### 2.1 I Componenti BDI
- **Beliefs (Credenze)**: La rappresentazione esplicita e dinamica che l'agente possiede dell'ambiente circostante e di se stesso. Possono essere incomplete o errate.
- **Desires (Desideri / Scopi Potenziali)**: Gli stati finali del mondo che l'agente desidererebbe idealmente realizzare. Possono essere tra loro mutuamente incompatibili (es. massimizzare la velocità e minimizzare il consumo di carburante).
- **Intentions (Intenzioni)**: Il sottoinsieme coerente di desideri che l'agente ha scelto attivamente di perseguire dopo la fase di deliberazione. Le intenzioni vincolano le scelte future, fungono da filtro di ammissibilità per nuovi piani e persistono nel tempo (*commitment*).

### 2.2 Il Loop di Controllo BDI Astratto
```pascal
procedure BDI-Loop
begin
    B := B0;       // Credenze iniziali
    I := I0;       // Intenzioni iniziali
    while true do
        p := get_percept();
        B := belief_revision(B, p);
        D := generate_options(B, I);
        I := filter(B, D, I);
        pi := plan(B, I);
        while not (empty(pi) or succeeded(I, B) or impossible(I, B)) do
            alpha := hd(pi);
            execute(alpha);
            pi := tail(pi);
            p := get_percept();
            B := belief_revision(B, p);
            if reconsider(I, B) then
                D := generate_options(B, I);
                I := filter(B, D, I);
            end-if
        end-while
    end-while
end
```

---

## 3. Sistemi Multi-Agente e Teoria dei Giochi

Nel Capitolo 11, il testo formalizza le interazioni strategiche tra agenti razionali autonomi mediante i concetti fondamentali della teoria dei giochi classica:
- **Equilibrio di Nash**: Un profilo di strategie in cui nessun agente ha incentivo a deviare unilateralmente dalla propria azione scelta.
- **Ottimalità Paretiana**: Una configurazione di utilità per cui non è possibile migliorare il benessere di un agente senza peggiorare quello di almeno un altro agente.
- **Dilemma del Prigioniero**: Modello formale dell'incompatibilità intrinseca tra razionalità individuale (deflazione dominante) e razionalità collettiva (cooperazione ottimale).

---

## 4. Rilevanza Architetturale per il Transpiler BDI C++
Il nostro transpiler implementa in C++ nativo l'essenza dell'architettura descritta da Wooldridge:
- La separazione tra Deliberazione e Pianificazione si traduce nella netta suddivisione tra la valutazione delle guardie di contesto (`Plan::context`) e la pipeline attuativa delle intenzioni.
- La funzione `reconsider` viene valutata in modo quasi istantaneo a ogni frame tramite il confronto di flag di modifiche nella base di credenze, consentendo all'agente di riconsiderare tempestivamente i propri piani senza incorrere nell'overhead degli interpreti interpretati.
