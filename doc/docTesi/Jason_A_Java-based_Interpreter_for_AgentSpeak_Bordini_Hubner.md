# Jason: A Java-based Interpreter for AgentSpeak

**Autori:** Rafael H. Bordini, Jomi Fred Hübner  
**Anno:** 2005 / 2007  
**Pubblicazione:** *Proceedings of the 4th International Joint Conference on Autonomous Agents and Multiagent Systems (AAMAS)* / *Post-proceedings*, Springer / ACM  
**File Associato:** `Jason_A_Java-based_Interpreter_for_AgentSpeak_Bordini_Hubner.pdf`

---

## 1. Obiettivo e Tesi Principale
Questo documento sintetizza l'architettura tecnica e le funzionalità fondazionali di **Jason**, l'interprete open-source di riferimento a livello mondiale per il linguaggio AgentSpeak(L). Bordini e Hübner presentano l'architettura interna del motore, l'integrazione del ragionamento basato su clausole con il supporto alla comunicazione FIPA-ACL e l'estendibilità del runtime Java mediante azioni interne personalizzate (*Internal Actions*).

---

## 2. Architettura e Concetti Chiave

### 2.1 Estensioni Chiave di Jason rispetto ad AgentSpeak(L) Originale
1. **Annotazioni sui Termini e Tracciamento delle Fonti:**
   Ogni credenza può essere annotata con metadati, in particolare la sorgente della percezione: `danger[source(percept)]` o `enemy_spotted[source(scout_agent)]`.
2. **Supporto Completo alla Comunicazione FIPA-ACL:**
   Primitivi di comunicazione dichiarativa `.send(receiver, performative, content)` che aggiornano automaticamente le basi di credenze e le code degli eventi degli agenti.
3. **Piani di Fallimento (`-!g`):**
   Supporto nativo per la gestione del fallimento degli obiettivi, scatenando piani di recovery quando un'azione atomica o un sub-goal fallisce.
4. **Internal Actions Estensibili (`.action`):**
   Meccanismo di escape che consente ai piani di invocare metodi Java esterni (es. `.print`, `.length`, o calcoli matematici complessi).

### 2.2 Il Ciclo di Deliberazione (Reasoning Cycle)
Il runtime esegue ciclicamente 10 fasi rigorose:
1. Percezione dell'ambiente e aggiornamento delle credenze;
2. Ricezione dei messaggi in ingresso;
3. Selezione di un evento dalla coda ($S_E$);
4. Ricerca dei piani rilevanti ($RelPlans$);
5. Valutazione dei contesti tramite unificazione logica per trovare i piani applicabili ($AppPlans$);
6. Selezione del piano preferito ($S_O$);
7. Creazione o aggiornamento dell'intenzione ($I$);
8. Selezione dell'intenzione da eseguire ($S_I$);
9. Esecuzione del prossimo passo dell'intenzione (azione fisica, azione interna o sub-goal);
10. Rilascio delle intenzioni completate o fallite.

---

## 3. Rilevanza e Collegamento con il Progetto VESNAPRO C++ (BDI_AGENT)

1. **Benchmark e Compatibilità Semantica:** Jason costituisce il punto di riferimento assoluto per la nostra ricerca. Il compilatore e il runtime di *VESNAPRO C++* supportano la semantica del ciclo di ragionamento di Jason (annotazioni `source()`, trigger `+!`, `-!`, azioni interne), replicandone il comportamento deliberativo ma ottenendo ordini di grandezza di vantaggio prestazionale.
2. **Benchmark Quantitativo della Tesi:** Nel Capitolo 6 della tesi, i benchmark comparativi tra Jason (JVM) e *VESNAPRO C++* mostrano una riduzione del tempo di esecuzione di oltre 40x e l'eliminazione dei freeze causati dal garbage collector di Java.
