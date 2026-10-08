# Jadex: A BDI Reasoning Engine
**Autori:** Alexander Pokahr, Lars Braubach, Winfried Lamersdorf  
**Anno:** 2005  
**Pubblicazione:** *Extending Web Services Technologies: The Use of Multi-Agent Approaches*, Springer, pp. 149–174  
**Titolo Originale:** *Jadex: A BDI Reasoning Engine*  
**Traduzione Integrale e Fedele ad Uso Accademico**

---

## Abstract

Il framework *Jadex* introduce un'evoluzione pragmatica del modello BDI integrando la programmazione orientata agli oggetti convenzionale (Java) con il ragionamento dichiarativo orientato agli obiettivi. A differenza dei linguaggi logici puri come AgentSpeak, in Jadex le credenze sono oggetti Java ordinari (*Java Beans*) e le definizioni dell'agente sono incapsulate in file descrittivi XML denominati *ADF (Agent Definition File)*. Questo articolo illustra l'architettura del motore Jadex, il ciclo di vita esteso degli scopi (perform, achieve, query, maintain) e il modello di deliberazione basato su inibizione di obiettivi (*Goal Deliberation via Inhibition*).

---

## 1. L'Architettura Basata su ADF e Integrazione Java

Jadex abbandona la sintassi logica a clausole di Horn a favore di una separazione tra specifica dichiarativa e implementazione procedurale:
- **Agent Definition File (ADF - XML)**: Definisce staticamente il tipo dell'agente, le credenze iniziali, i tipi di obiettivi ammissibili, le precondizioni dei piani ed i binding di eventi.
- **Piani come Classi Java**: Il corpo procedurale di un piano è una classe Java ordinaria che estende la classe base `Plan` e sovrascrive il metodo `body()`.
- **BeliefBase basata su JavaBeans**: Le credenze supportano il pattern Observer; quando una proprietà Java muta (`firePropertyChange`), il motore BDI scatena automaticamente la rivalutazione dei contesti dei piani associati.

---

## 2. Il Ciclo di Vita Esteso degli Obiettivi (Goals)

Mentre in AgentSpeak(L) classico gli obiettivi sono prevalentemente scopi di raggiungimento (`achieve goals`), Jadex formalizza quattro categorie distinte di scopi:

1. **Perform Goal**: L'agente mira puramente a eseguire una determinata attività procedurale, indipendentemente dallo stato finale del mondo (es. pattugliare un perimetro per 10 minuti).
2. **Achieve Goal**: L'agente mira a condurre il mondo in uno stato specifico in cui una data proprietà logica valuta a Vero (es. raggiungere la destinazione $(X, Y)$).
3. **Query Goal**: L'agente deve determinare il valore di una proprietà informativa sconosciuta ispezionando la base di credenze o interrogando altri agenti.
4. **Maintain Goal**: L'agente ha lo scopo di mantenere permanentemente vera una determinata condizione di equilibrio o sicurezza (es. mantenere il livello della batteria sopra il 20%). Se la condizione decade, il motore attiva immediatamente un piano correttivo finché lo stato sicuro non viene ripristinato.

---

## 3. Deliberazione Dinamica e Inibizione di Obiettivi (Easy Deliberation)

Uno dei contributi teorico-ingegneristici più significativi di Jadex è il meccanismo di **Inibizione degli Obiettivi** per prevenire il conflitto tra intenzioni concorrenti:
- Gli obiettivi possono essere dichiarati incompatibili mediante regole esplicite di inibizione (`inhibits` tags nell'ADF):
  $$\text{Goal } G_1 \text{ inibisce Goal } G_2 \quad \text{se } \text{condizione}(B)$$
- Finché l'obiettivo $G_1$ (es. difendersi da un attacco critico) è attivo, l'obiettivo $G_2$ (es. raccogliere risorse) rimane in stato sospeso e non viene considerato per la pianificazione, evitando lo spreco di risorse computazionali e comportamenti caotici.

---

## 4. Rilevanza Architetturale per il Transpiler BDI C++
Dal modello Jadex, il nostro transpiler BDI mutua:
1. **La Tipizzazione Forte degli Obiettivi**: Il supporto nel nostro transpiler sia per obiettivi di raggiungimento (`!goal`) sia per condizioni persistenti di monitoraggio, compilate direttamente in macchine a stati senza allocazioni di garbage collector.
2. **Piani Procedurali Compilati**: In Jadex i piani sono classi Java con codice imperativo; nel nostro sistema transpiler i piani AgentSpeak vengono transpilati direttamente in metodi e lambda C++ a zero costo di astrazione, superando sia l'interprete logico sia l'overhead della JVM.
