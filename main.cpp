#include <iostream>
#include <string>

using namespace std;

class Giocattolo {
protected:
    string nome;
public:
    Giocattolo(const string& n) : nome(n) {}
    virtual ~Giocattolo() = default;
    virtual string funzione() const {return "funzione";}
    void stampa() const {cout << nome << ": " << funzione() << endl;};
};

class Peluche : virtual public Giocattolo {
public:
    Peluche(const string& n) : Giocattolo(n) {}
    virtual ~Peluche() = default;
    string funzione() const override {return "si abbraccia";}
};

class Carillon : virtual public Giocattolo {
public:
    Carillon(const string& n) : Giocattolo(n) {}
    virtual ~Carillon() = default;
    string funzione() const override {return "suona una melodia";}
};

class PelucheCarillon : public Peluche, public Carillon {
public:
    PelucheCarillon(const string& n) : Giocattolo(n), Peluche(n), Carillon(n){}
    string funzione() const override {return Peluche::funzione() + " e " + Carillon::funzione();}
};

int main() {

    Giocattolo* p = new Peluche("Orso");
    Giocattolo* c = new Carillon("Stella");
    Giocattolo* pc = new PelucheCarillon("Ninna");

    p->stampa();
    c->stampa();
    pc->stampa();

    delete(c);
    delete(p);
    delete(pc);

    return 0;
}