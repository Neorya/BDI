# Résolution d'équations dans des langages d'ordre 1, 2, ... omega (Thèse d'État)

**Autore:** Gérard Huet  
**Anno:** 1976  
**Istituzione:** Université Paris VII  
**File Associato:** `Resolution_d_equations_dans_des_langages_d_ordre_1_2_omega_Huet.pdf`

---

## 1. Obiettivo e Tesi Principale
Questa monumentale *Thèse d'État* di Gérard Huet è una delle pietre miliari storiche dell'informatica teorica e della logica matematica. Huet affronta e risolve formalmente il problema dell'unificazione di termini non solo nel primo ordine, ma nelle logiche di ordine superiore ($\lambda$-calcolo tipizzato e logica di ordine $\omega$). L'opera contiene la dimostrazione della semi-decidibilità dell'unificazione del secondo e terzo ordine (mentre l'unificazione del secondo ordine è indecidibile in generale), e introduce l'algoritmo di unificazione di ordine superiore (Pre-unification Algorithm di Huet), divenuto la base di sistemi come Coq e Isabelle.

---

## 2. Architettura e Concetti Chiave

### 2.1 Unificazione nel Primo Ordine vs. Ordine Superiore
- **Primo Ordine ($1^{\text{er}}$ ordre):** Le variabili rappresentano solo individui/termini. L'unificazione è decidibile e ammette sempre un unificatore più generale (MGU) unico a meno di ridenominazione di variabili.
- **Ordine Superiore ($2^{\text{ème}}, \dots, \omega$ ordre):** Le variabili possono rappresentare funzioni o predicati. L'unificazione deve operare sotto le regole di conversione del $\lambda$-calcolo ($\alpha$-conversione, $\beta$-riduzione, $\eta$-espansione). Non esiste un unico MGU; possono esistere insiemi infiniti di unificatori massimali incomparabili.

### 2.2 L'Algoritmo di Pre-Unificazione di Huet
Huet dimostra che il nucleo critico dell'unificazione di ordine superiore può essere gestito dividendo le equazioni in due classi:
1. **Rigid-Rigid Pairs:** Equazioni in cui entrambe le teste dei termini sono costanti o variabili vincolate. Queste possono essere decomposte deterministically come nel primo ordine.
2. **Flex-Rigid & Flex-Flex Pairs:** Equazioni in cui almeno una testa è una variabile libera. Huet dimostra che le coppie Flex-Flex ammettono sempre unificatori banali, consentendo all'algoritmo di concentrarsi sulle coppie Flex-Rigid generando un albero di ricerca di pre-unificatori.

---

## 3. Rilevanza e Collegamento con il Progetto VESNAPRO C++ (BDI_AGENT)

1. **Inquadramento Teorico della Logica Computazionale:** La tesi cita la tesi di Huet (`TEXsi/background.tex:197`) per delineare i confini teorici della decidibilità dell'unificazione, chiarendo che AgentSpeak(L) e *VESNAPRO C++* si posizionano rigorosamente nel frammento di **primo ordine** senza uguaglianza associativa o di ordine superiore, dove l'MGU è unico e computabile in tempo lineare/quasi-lineare.
2. **Rigore Formale nella Tesi:** La presenza di questo documento storico originale di Huet nella bibliografia conferisce massima solidità e autorevolezza matematica al background teorico sull'unificazione logica.
