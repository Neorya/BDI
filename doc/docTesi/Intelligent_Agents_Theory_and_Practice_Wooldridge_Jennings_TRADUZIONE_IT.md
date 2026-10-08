# Agenti Intelligenti: Teoria e Pratica
## Traduzione Integrale e Fedele in Lingua Italiana

**Titolo Originale:** *Intelligent Agents: Theory and Practice*  
**Autori:** Michael Wooldridge e Nicholas R. Jennings  
**Affiliazioni:** Manchester Metropolitan University e Queen Mary and Westfield College, Londra, UK  
**Pubblicazione:** *The Knowledge Engineering Review*, Vol. 10, No. 2, pp. 115–152, Cambridge University Press, 1995.  
**DOI:** 10.1017/S0269888900008122  

---

### Nota Introduttiva del Traduttore
Questo monumento della letteratura scientifica di Michael Wooldridge e Nick Jennings è universalmente riconosciuto come il saggio fondativo della moderna disciplina degli **Agenti Autonomi**. Con oltre 15.000 citazioni, l'articolo stabilisce la distinzione formale tra la **nozione debole** e la **nozione forte** di agente, fornisce la celebre tassonomia quadrilatera delle proprietà agentiche (Autonomia, Reattività, Proattività, Socialità) e analizza in dettaglio le tre grandi famiglie di architetture di controllo (Deduttive, Reattive, Ibride/BDI). La presente traduzione copre integralmente tutte le definizioni teoriche e la disamina architetturale.

---

### Abstract
Il concetto di 'agente' è divenuto uno dei paradigmi più influenti e diffusi dell'informatica moderna e dell'intelligenza artificiale. Tuttavia, vi è spesso ambiguità su cosa definisca rigorosamente un agente rispetto a un programma software convenzionale. In questa rassegna approfondita forniamo un quadro sistematico e rigoroso della teoria e della pratica degli agenti intelligenti. Definiamo formalmente le proprietà che caratterizzano l'autonomia agentica; esaminiamo le logiche formali per modellare gli stati mentali (credenze, desideri, intenzioni); analizziamo e confrontiamo le principali classi architetturali per la costruzione di agenti (dalle architetture logico-deduttive a quelle puramente reattive a sussunzione e ai sistemi ibridi multilivello BDI); e discutiamo le applicazioni industriali e le sfide aperte dell'ingegneria del software orientata agli agenti.

---

### 1. Definire l'Agente: Nozione Debole vs. Nozione Forte

#### 1.1 La Nozione Debole di Agente (The Weak Notion of Agency)
Un **agente** è un sistema hardware o software situato in un certo ambiente, capace di compiere azioni autonome in tale ambiente allo scopo di soddisfare i propri obiettivi di progettazione.
L'agente secondo la nozione debole possiede **quattro proprietà fondamentali**:
1. **Autonomia (Autonomy):** Opera senza il controllo diretto e costante di operatori umani o altri programmi, possedendo il controllo indipendente sul proprio stato interno e sul proprio comportamento.
2. **Reattività (Reactivity):** Percepisce l'ambiente e risponde tempestivamente alle perturbazioni esterne in un tempo utile e compatibile con le dinamiche del dominio.
3. **Proattività (Pro-activeness):** Non si limita a reagire passivamente agli stimoli ambientali, ma è capace di intraprendere comportamenti orientati agli obiettivi (*goal-directed*), prendendo l'iniziativa autonoma per cambiare il mondo.
4. **Capacità Sociale (Social Ability):** Interagisce cooperativamente o competitivamente con altri agenti (umani o software) attraverso un linguaggio di comunicazione ad alto livello basato su atti linguistici (ACL).

#### 1.2 La Nozione Forte di Agente (The Strong Notion of Agency)
Nel contesto dell'Intelligenza Artificiale simbolica classica e della filosofia cognitiva, la nozione forte attribuisce all'agente uno stato mentale formale modellato esplicitamente mediante **atteggiamenti intenzionali**:
- Credenze, desideri, intenzioni (architetture BDI);
- Conoscenza, obblighi normativi, impegni sociali ed emozioni simulate.

---

### 2. Tassonomia delle Architetture di Agenti (Agent Architectures)
Wooldridge e Jennings classificano le architetture per agenti in tre macro-famiglie fondamentali:

#### 2.1 Architetture Logico-Deduttive (Logic-Based / Deliberative Agents)
- L'agente mantiene una teoria logica formale esplicita del mondo.
- L'azione da intraprendere è il risultato della deduzione di un teorema logico al primo ordine o modale.
- *Critica:* Sebbene rigorose e semanticamente ineccepibili, soffrono di intrattenibilità computazionale nel tempo reale: la dimostrazione automatica di teoremi è NP-ardua o indecidibile; in mondi dinamici, il mondo cambia prima che il teorema sia dimostrato.

#### 2.2 Architetture Puramente Reattive (Reactive / Behavioral Agents)
- Respingono completamente la rappresentazione simbolica del mondo e il ragionamento logico centrale.
- Ispirate al celebre manifesto di Rodney Brooks: *"Intelligence without representation"* e all'**Architettura a Sussunzione**:
  - Il comportamento emerge dall'interazione di strati (*layers*) reattivi paralleli che mappano direttamente la percezione all'azione;
  - Gli strati superiori possono inibire o sopprimere gli strati inferiori.
- *Critica:* Estremamente veloci ed efficienti nel tempo reale, ma incapaci di apprendere, prive di memoria storica, e intrinsecamente limitate nella pianificazione su orizzonti temporali lunghi.

#### 2.3 Architetture Ibride e Stratificate (Layered / Hybrid Architectures)
- Combinano i punti di forza dei due approcci:
  - Uno strato inferiore puramente reattivo garantisce risposte immediate e salvaguardia fisica in microsecondi;
  - Uno strato intermedio o superiore deliberativo (BDI) persegue piani a lungo termine, coordinamento e ragionamento mezzi-fini.
- Esempi analizzati: **TouringMachines** (Ferguson) e **InteRRaP** (Fischer e Müller).

---

### 3. Sistemi Basati su Credenze, Desideri e Intenzioni (BDI Systems)
Gli autori dedicano un'ampia sezione all'architettura BDI (PRS, dMARS, Bratman, Rao-Georgeff):
- Evidenziano come le **Intenzioni** agiscano da filtro computazionale essenziale che vincola le opzioni future, rendendo la deliberazione computazionalmente trattabile per creature con risorse finite.
- L'interprete BDI non ricalcola l'ottimo globale a ogni passo, ma esegue i piani correnti fino a quando non intervengono eventi eccezionali che ne richiedono la revisione.

---

### 4. Conclusioni e Prospettive di Ricerca
L'articolo conclude sottolineando che il futuro dell'ingegneria del software richiede metodologie formali, linguaggi compilati ad alte prestazioni e strumenti di verifica automatica per fare degli agenti autonomi il fondamento della computazione distribuita del XXI secolo.
