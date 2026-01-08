#include <iostream>
#include <vector>
#include <memory>
#include <string>

using namespace std;


class Pozycja {
protected:
    string tytul;
    bool wypozyczona;

public:
    Pozycja(string t) : tytul(t), wypozyczona(false) {}
    virtual ~Pozycja() {}

    virtual void wypiszInformacje() const = 0;
    virtual string typ() const = 0;

    void wypozycz() { wypozyczona = true; }
    void zwroc() { wypozyczona = false; }
    bool czyWypozyczona() const { return wypozyczona; }
    string getTytul() const { return tytul; }
};


class Ksiazka : public Pozycja {
    string autor;

public:
    Ksiazka(string t, string a) : Pozycja(t), autor(a) {}

    void wypiszInformacje() const override {
        cout << "Ksiazka: " << tytul << ", Autor: " << autor
             << ", Wypozyczona: " << (wypozyczona ? "Tak" : "Nie") << endl;
    }

    string typ() const override { return "Ksiazka"; }
};


class Czasopismo : public Pozycja {
    int numer;

public:
    Czasopismo(string t, int n) : Pozycja(t), numer(n) {}

    void wypiszInformacje() const override {
        cout << "Czasopismo: " << tytul << ", Numer: " << numer
             << ", Wypozyczona: " << (wypozyczona ? "Tak" : "Nie") << endl;
    }

    string typ() const override { return "Czasopismo"; }
};

class Biblioteka {
    vector<shared_ptr<Pozycja>> zasoby;

public:
    void dodajPozycje(shared_ptr<Pozycja> p) {
        zasoby.push_back(p);
    }

    void wypiszZasoby() const {
        for (const auto& p : zasoby) {
            p->wypiszInformacje();
        }
    }

    void wypozyczPozycje(const string& tytul) {
        for (auto& p : zasoby) {
            if (p->getTytul() == tytul && !p->czyWypozyczona()) {
                p->wypozycz();
                cout << "Wypozyczono: " << tytul << endl;
                return;
            }
        }
        cout << "Pozycja niedostepna lub juz wypozyczona." << endl;
    }
};

int main() {
    Biblioteka b;

    b.dodajPozycje(make_shared<Ksiazka>("Wiedzmin", "Andrzej Sapkowski"));
    b.dodajPozycje(make_shared<Czasopismo>("National Geographic", 202));

    b.wypiszZasoby();

    b.wypozyczPozycje("Wiedzmin");
    b.wypiszZasoby();

    return 0;
}
