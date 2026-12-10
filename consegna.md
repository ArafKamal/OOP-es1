**Istruzioni.** Non si usa il computer. Si risponde tutto sul foglio protocollo, indicando la lettera della domanda (per esempio b2), e motivando ogni risposta. Riga `[n]` indica la riga dell'output che inizia con `[n]`, prodotta dalle istruzioni con il commento `// [n]`. Voto = punteggio arrotondato al mezzo voto. La lettura (a–d) vale al massimo 6,5: per un voto da 7 in su serve anche l'esercizio e).

---

### Griglia di valutazione

| Voce | Contenuto valutato | Punti |
| :--- | :--- | :--- |
| a | Lettura: output del programma (righe `[1]`–`[8]`) | 2,5 |
| b | Lettura: ragionamento all'indietro | 1,5 |
| c | Lettura: effetto di tre modifiche al programma | 1,5 |
| d | Lettura: domanda di teoria | 1 |
| e | Scrittura: progetto e codice di un diamante | 3,5 |
| **Totale** | | **10** |

---

### Parte 1 – Leggi il codice: il computer convertibile

Un computer convertibile (2 in 1) è sia un portatile sia un tablet. Il programma compila senza errori.

```cpp
#include <iostream>
#include <string>
using namespace std;

class Computer {
protected:
    string nome;
public:
    Computer(const string& n) : nome(n) { cout << "C(" << nome << ") "; }
    virtual ~Computer() { cout << "~C "; }
    virtual string comandi() const { return "nessuno"; }
    virtual int ore() const { return 3; }
    string sistema() const { return "Linux"; }
    void scheda() const {
        cout << nome << ": " << comandi() << ", " << ore()
             << " ore, " << sistema() << endl;
    }
};

class Portatile : virtual public Computer {
public:
    Portatile(const string& n) : Computer(n + "-P") { cout << "P "; }
    ~Portatile() override { cout << "~P "; }
    string comandi() const override { return "tastiera"; }
    int ore() const override { return 6; }
};

class Tablet : virtual public Computer {
public:
    Tablet(const string& n) : Computer(n + "-T") { cout << "T "; }
    ~Tablet() override { cout << "~T "; }
    int ore() const override { return 8; }
    string sistema() const { return "Android"; }
};

class Convertibile : public Portatile, public Tablet {
public:
    Convertibile(const string& n)
        : Computer(n), Portatile(n), Tablet(n) { cout << "CV "; }
    ~Convertibile() override { cout << "~CV "; }
    int ore() const override {
        return Portatile::ore() + Tablet::ore() / 2;
    }
};

int main() {
    cout << "[1] "; Convertibile x("Flip"); cout << endl;               // [1]
    cout << "[2] "; x.scheda();                                        // [2]
    Portatile* p = &x;
    Tablet* t = &x;
    Computer* c = &x;
    cout << "[3] " << p->comandi() << " " << t->comandi()
         << " " << c->comandi() << endl;                               // [3]
    cout << "[4] " << p->sistema() << " " << t->sistema()
         << " " << c->sistema() << endl;                               // [4]
    cout << "[5] " << c->ore() << " " << p->Portatile::ore()
         << " " << x.Computer::ore() << endl;                          // [5]
    cout << "[6] "; Computer* q = new Tablet("Mini");                   // [6]
    q->scheda();                                                       // [6]
    cout << "[7] "; delete q; cout << endl;                            // [7]
    cout << "[8] ";                                                    // [8]
    return 0;                                                          // [8]
}
```

---

**a)** Scrivete l'output delle righe `[1]`, `[2]`, `[3]`, `[4]`, `[5]`, `[6]`, `[7]`, `[8]`.

**b)** Ragionate all'indietro.

* **(1)** Senza modificare nessun'altra riga, quale valore dovrebbe restituire `Tablet::ore()` perché la riga `[2]` stampi `13 ore`? Attenzione: potrebbe esserci più di una risposta.
* **(2)** Nella riga `[1]` il costruttore di `Computer` stampa il nome `Flip`, mentre nella riga `[6]` stampa `Mini-T`. Spiegate perché: chi decide come viene costruita la base virtuale?

**c)** Ciascuna delle tre modifiche seguenti si applica da sola al programma originale. Per ognuna dite se il programma compila. Se non compila, spiegate perché; se compila, indicate quali righe dell'output cambiano e come.

1. Si toglie `virtual` dall'ereditarietà di `Tablet`: `class Tablet : public Computer`.
2. Si aggiunge nella classe `Tablet` il metodo `string comandi() const override { return "touch"; }`.
3. Nella classe `Computer` il metodo `sistema()` diventa `virtual`.

**d)** Nella riga `[5]` le tre chiamate riguardano lo stesso oggetto, ma solo la prima esegue la versione di `Convertibile`. Spiegate perché, usando i termini *legame statico* e *legame dinamico*.

---

### Parte 2 – Scrivete il codice: il peluche carillon

**e)** Un peluche carillon è sia un peluche sia un carillon. Scrivete le quattro classi della tabella.

| Classe | Deriva da | Che cosa contiene e che cosa fa |
| :--- | :--- | :--- |
| `Giocattolo` | – | Attributo `nome` (`string`, non pubblico) e costruttore [testo parzialmente tagliato a destra]. `funzione()`: restituisce che cosa fa il giocattolo; le [testo tagliato] ridefiniscono e `stampa()` deve usare la versione de [testo tagliato]. `stampa()`: stampa `nome: funzione` (per esempio `Or [testo tagliato] abbraccia`); scritto solo qui, non virtuale. |
| `Peluche` | `Giocattolo` | `funzione()` restituisce `"si abbraccia"`. |
| `Carillon` | `Giocattolo` | `funzione()` restituisce `"suona una melodia"`. |
| `PelucheCarillon` | `Peluche` e `Carillon` | Un solo `nome` (problema del diamante). `funzione()` [testo tagliato] abbraccia e suona una melodia" chiamando `funz` [testo tagliato] e di `Carillon`, senza riscrivere le parole. |

Il **`main()`**. Create gli oggetti con `new`, usateli tramite puntatori a `Giocattolo` e alla fine liberate la memoria. Deve stampare **esattamente** l'output a destra. *(Nota: nell'immagine l'output a destra risulta parzialmente tagliato sull'ultima riga)*

```text
Orso: si abbraccia
Stella: suona una melodia
Ninna: si abbraccia e suona una [tagliato]
```