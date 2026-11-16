# Real-Time Collision Detection (BVH e Octrees)
**Autore:** Christer Ericson  
**Anno:** 2004  
**Pubblicazione:** *Morgan Kaufmann Publishers* (Series in Interactive 3D Technology)  
**Titolo Originale:** *Real-Time Collision Detection*  
**Sintesi delle Parti Chiave ad Uso Tesi (Cap. 8.3)**

---

## 1. Strutture di Partizionamento Spaziale per Query Real-Time

Per gestire query geometriche continue nei videogiochi (come *line-of-sight*, visibilità dinamica e raycast) senza testare ogni oggetto della scena in $\mathcal{O}(K)$, Ericson formalizza due strutture gerarchiche fondamentali:

### 1.1 Bounding Volume Hierarchies (BVH)
- **Cos'è:** un albero in cui ogni nodo racchiude un gruppo di oggetti o triangoli dentro un volume semplice (*AABB*, *OBB* o sfere). I nodi foglia contengono le primitive reali; i nodi interni contengono l'unione dei volumi figli.
- **Come velocizza i raycast:** quando si lancia un raggio (es. dalla guardia al giocatore per verificare la linea di vista), si testa prima il volume radice; se il raggio non interseca un nodo interno, l'intero sotto-albero viene scartato in blocco (**pruning**), riducendo la ricerca da lineare a logaritmica $\mathcal{O}(\log K)$.

### 1.2 Octree
- **Cos'è:** una suddivisione ricorsiva regolare dello spazio 3D in 8 ottanti cubici (versione 3D del *Quadtree* 2D).
- **Vantaggi e limiti:** molto rapido per aggiornamenti spaziali locali e query di prossimità in ambienti statici/griglie; meno flessibile dei BVH quando la geometria è molto sbilanciata o in rapido movimento.

---

## 2. Collegamento con *VESNAPRO C++* (Cap. 8.3.1)

I trigger spaziali *push* di Godot (`Area2D`/`Area3D`) funzionano bene per eventi discreti (ingresso/uscita da una zona), ma per percezioni passive continue come l'occlusione dinamica della linea di vista devono essere affiancati da **BVH/Octree + raycast on-demand**.
