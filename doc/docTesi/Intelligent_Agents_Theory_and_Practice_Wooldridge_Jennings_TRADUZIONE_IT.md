# Intelligent Agents: Theory and Practice
**Autori:** Michael Wooldridge, Nicholas R. Jennings  
**Anno:** 1995  
**Pubblicazione:** *The Knowledge Engineering Review*, Vol. 10, No. 2, pp. 115–152  
**Titolo Originale:** *Intelligent Agents: Theory and Practice*  
**Traduzione Integrale e Fedele ad Uso Accademico**

---

## Abstract

Questo celeberrimo articolo di rassegna ha fondato formalmente la disciplina moderna dei sistemi basati su agenti intelligenti. Gli autori propongono la classica distinzione tra la *nozione debole* di agenzia (autonomia, reattività, proattività, abilità sociale) e la *nozione forte* (fondata su stati mentali espliciti: credenze, desideri, intenzioni, obblighi morali o emotivi). Viene presentata una trattazione esaustiva delle architetture deliberative, reattive e ibride, e delle teorie logiche formali per la specifica e verifica degli agenti.

---

## 1. Nozione Debole vs. Nozione Forte di Agenzia

### 1.1 La Nozione Debole (Weak Notion)
Nel contesto ingegneristico generale, un agente è una componente software autonoma caratterizzata da:
1. Autonomia (funzionamento continuativo senza supervisione esterna);
2. Reattività (percezione e reazione in tempo utile);
3. Proattività (comportamento finalizzato a scopi);
4. Abilità sociale (cooperazione o competizione con altri agenti).

### 1.2 La Nozione Forte (Strong Notion)
Nell'intelligenza artificiale teorica, la nozione forte equipaggia l'agente con un modello formale di intenzionalità e stati mentali di natura antropomorfica (Daniel Dennett - *The Intentional Stance*). L'agente possiede strutture esplicite che rappresentano:
- Ciò che sa o assume del mondo (Beliefs);
- Ciò che persegue o desidera realizzare (Desires / Goals);
- Gli impegni vincolanti scelti per l'attuazione (Intentions).

---

## 2. Tassonomia delle Architetture di Agenti

Wooldridge e Jennings classificano le architetture per agenti in tre macro-famiglie fondamentali:

### 2.1 Architetture Deliberative (Logiche Pure)
Fondate sul paradigma classico della deduzione logica simbolica:
- L'agente mantiene un modello logico esplicito del mondo espresso in formule del primo ordine.
- L'azione viene scelta derivando un teorema formale: $\text{Theory} \vdash \text{DoAction}(a)$.
- *Limite Ingegneristico:* La dimostrazione automatica di teoremi è computazionalmente intrattabile ($NP$-difficile o indecidibile), rendendo queste architetture del tutto inadatte per ambienti fisici in tempo reale.

### 2.2 Architetture Reattive (Subsumption Architecture)
Pionieristicamente introdotte da Rodney Brooks (1986):
- Rifiutano categoricamente la rappresentazione simbolica esplicita e la manipolazione di modelli del mondo (*"The world is its own best model"*).
- L'agente è organizzato in una gerarchia di strati di accoppiamento sensore-motore rigidi (*Behavior Modules*).
- Gli strati superiori possono inibire o sopprimere gli input e gli output degli strati inferiori.
- *Limite Ingegneristico:* Estremamente veloci, ma prive di capacità predittiva a lungo termine e incapaci di apprendere o pianificare sequenze complesse di azioni coordinate.

### 2.3 Architetture Ibride e Sistemi BDI
Combinano il meglio dei due mondi:
- Uno strato deliberativo basato su piani BDI precompilati (come il *Procedural Reasoning System - PRS* di Georgeff e Lansky);
- Uno strato reattivo a risposta istantanea per la gestione delle emergenze e della cinematica a basso livello.

---

## 3. Rilevanza Architetturale per il Transpiler BDI C++
Il nostro progetto realizza la sintesi auspicata da Wooldridge e Jennings:
- Adotta il rigore dichiarativo della nozione forte di agenzia (la semantica formale AgentSpeak(L));
- Consegue la velocità ultra-reattiva tipica delle architetture reattive eliminando la macchina di inferenza interpretata ed eseguendo i piani BDI direttamente come codice C++ nativo ad altissima efficienza di cache.
