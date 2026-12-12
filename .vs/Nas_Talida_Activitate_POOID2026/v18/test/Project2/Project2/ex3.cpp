
#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <list>
#include <exception>

using namespace std;

class Exceptie : public exception {
private:
    string mesaj;
public:
    Exceptie(const char* mesaj) : mesaj(mesaj) {}

    const char* what() const noexcept override {
        return mesaj.c_str();
    }
};

class Autor {
private:
    string nume;
    int varsta;

public:
    Autor(string nume = "Necunoscut", int varsta = 30)
        : nume(nume), varsta(varsta) {
    }

    string getNume() const {
        return nume;
    }

    int getVarsta() const {
        return varsta;
    }

    void setNume(string nume) {
        this->nume = nume;
    }

    void setVarsta(int varsta) {
        this->varsta = varsta;
    }
};

class Carte {
protected:
    int cod;
    string titlu;
    int pagini;

public:
    static const int PAGINI_MINIME;

    Carte() : cod(0), titlu("Necunoscuta"), pagini(100) {}

    Carte(int cod, string titlu, int pagini)
        : cod(cod), titlu(titlu), pagini(pagini) {
        if (pagini < PAGINI_MINIME)
            throw Exceptie("Numar prea mic de pagini!");
    }

    virtual void afisare() {
        cout << "\nCod: " << cod;
        cout << "\nTitlu: " << titlu;
        cout << "\nPagini: " << pagini;
    }

    virtual float calculPret() = 0;

    virtual ~Carte() {}
};

const int Carte::PAGINI_MINIME = 10;

class CarteNoua : public Carte {
private:
    float pret;
    Autor autor;

public:
    CarteNoua() : Carte(), pret(50), autor() {}

    CarteNoua(int cod, string titlu, int pagini,
        float pret, string numeAutor, int varstaAutor)
        : Carte(cod, titlu, pagini), pret(pret),
        autor(numeAutor, varstaAutor) {
        if (pret <= 0)
            throw Exceptie("Pret invalid!");
    }

    void afisare() override {
        Carte::afisare();
        cout << "\nPret: " << pret;
        cout << "\nAutor: " << autor.getNume();
        cout << "\nVarsta autorului: " << autor.getVarsta();
    }

    float calculPret() override {
        return pret;
    }

    CarteNoua& operator=(const CarteNoua& c) {
        if (this != &c) {
            cod = c.cod;
            titlu = c.titlu;
            pagini = c.pagini;
            pret = c.pret;
            autor.setNume(c.autor.getNume());
            autor.setVarsta(c.autor.getVarsta());
        }
        return *this;
    }

    friend ofstream& operator<<(ofstream& fout, const CarteNoua& c) {
        fout << c.cod << " " << c.titlu << " "
            << c.pagini << " " << c.pret << " "
            << c.autor.getNume() << " "
            << c.autor.getVarsta() << endl;
        return fout;
    }

    friend ifstream& operator>>(ifstream& fin, CarteNoua& c) {
        int cod, pagini, varsta;
        float pret;
        string titlu, nume;

        if (fin >> cod >> titlu >> pagini >> pret >> nume >> varsta) {
            CarteNoua copie(cod, titlu, pagini, pret, nume, varsta);
            c = copie;
        }
        return fin;
    }
};

int main() {
    try {
        CarteNoua c1(1, "Baltagul", 150, 45, "Sadoveanu", 80);
        CarteNoua c2(2, "Ion", 200, 55, "Rebreanu", 60);
        CarteNoua c3(3, "Morometii", 300, 65, "Preda", 70);

        cout << "=== Carti ===\n";

        c1.afisare();
        c2.afisare();
        c3.afisare();

        cout << "\n\n=== Fisier text ===\n";

        ofstream fout("carti.txt");
        if (!fout.is_open())
            throw Exceptie("Nu se poate deschide fisierul!");

        fout << c1 << c2 << c3;
        fout.close();

        ifstream fin("carti.txt");
        if (!fin.is_open())
            throw Exceptie("Nu se poate citi fisierul!");

        CarteNoua citita;

        while (fin >> citita) {
            citita.afisare();
            cout << endl;
        }
        fin.close();

        cout << "\n=== Vector ===\n";

        vector<int> v;
        v.push_back(10);
        v.push_back(20);
        v.push_back(30);

        for (int i = 0; i < v.size(); i++)
            cout << v.at(i) << " ";

        cout << "\n";

        v.pop_back();

        for (int x : v)
            cout << x << " ";

        cout << "\n\n=== Lista ===\n";

        list<string> carti;
        carti.push_back("Baltagul");
        carti.push_back("Ion");
        carti.push_front("Morometii");

        for (string titlu : carti)
            cout << titlu << endl;

        cout << "\nPret carte: " << c1.calculPret();

    }
    catch (exception& e) {
        cout << "\nEroare: " << e.what();
    }

    return 0;
}
