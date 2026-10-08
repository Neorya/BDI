# Intelligent Agents: Theory and Practice

**Autori:** Michael Wooldridge e Nicholas R. Jennings  
**Anno:** 1995  
**Rivista:** *The Knowledge Engineering Review*, Vol. 10, Fascicolo 2, pp. 115–152  
**DOI / Link:** [10.1017/S0269888900008122](https://doi.org/10.1017/S0269888900008122)  
**File Associato:** `Intelligent_Agents_Theory_and_Practice_Wooldridge_Jennings.pdf`

---

## 1. Obiettivo e Tesi Principale
Questo è l'articolo di survey più influente e citato nella storia dell'intelligenza artificiale distribuita. Wooldridge e Jennings forniscono la prima trattazione organica e tassonomica completa della nozione di **agente intelligente**, distinguendo rigorosamente la nozione "debole" di agente (sistemi software con autonomia, reattività, proattività e socialità) dalla nozione "forte" (sistemi dotati di nozioni antropomorfiche ed epistemiche quali credenze, desideri, intenzioni, obblighi e conoscenza).

---

## 2. Architettura e Concetti Chiave

### 2.1 Nozione Debole vs. Nozione Forte di Agente
- **Nozione Debole (Weak Notion):** Proprietà hardware/software minime per considerare un programma un agente:
  1. *Autonomia:* Agire senza intervento umano diretto.
  2. *Reattività:* Percepire e rispondere al contesto.
  3. *Proattività:* Perseguire scopi a lungo termine tramite iniziativa autonoma.
  4. *Abilità Sociale:* Interazione con altri agenti tramite linguaggi di cooperazione.
- **Nozione Forte (Strong Notion):** Estensione dell'agente con costrutti di intelligenza artificiale teorica, in particolare lo stato mentale BDI fondato sulla razionalità pratica di Bratman e la formalizzazione tramite logiche multi-modali intensionali.

### 2.2 Tassonomia delle Architetture ad Agenti
Gli autori categorizzano i sistemi storici in tre grandi famiglie:
1. **Agenti Basati sulla Logica (Logic-Based):** Deduzione simbolica formale (es. *Concurrent METATEM*).
2. **Agenti Reattivi (Reactive):** Comportamenti emergenti privi di modelli simbolici complessi (es. architettura di sussunzione di Rodney Brooks).
3. **Architetture Belief-Desire-Intention (BDI):** Bilanciamento ottimale tra reattività e deliberazione (es. PRS di Georgeff e Lansky).
4. **Architetture Ibride e a Livelli:** Gerarchie a livelli orizzontali e verticali (es. *TouringMachines* di Ferguson, *InterRRaP* di Müller).

---

## 3. Rilevanza e Collegamento con il Progetto VESNAPRO C++ (BDI_AGENT)

1. **Collocazione Teorica della Tesi:** Nel Capitolo 1 e 2 della tesi, l'introduzione dell'agente intelligente adotta esattamente la duplice definizione di Wooldridge e Jennings, posizionando *VESNAPRO C++* nel filone degli agenti BDI forti ma ottimizzati per le esigenze di performance computazionale della nozione debole.
2. **Bilanciamento Deliberazione/Reazione:** La tesi risolve la sfida classica evidenziata da Wooldridge e Jennings: come mantenere la flessibilità della razionalità simbolica pratica senza soccombere alla lentezza del theorem proving deduttivo classico.
