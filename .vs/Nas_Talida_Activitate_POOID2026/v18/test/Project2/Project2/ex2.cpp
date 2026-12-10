
#include <iostream>
#include <string>
#include <fstream>
#include <exception>

using namespace std;

class Exceptie : public exception {
private:
    string mesaj;
public:
    Exceptie(string m) : mesaj(m) {}
    const char* what() const noexcept override {
        return mesaj.c_str();
    }
};

class Autor {
private:
    string nume;

public:
    Autor(string n = "Necunoscut") : nume(n) {}

    string getNume() const { return nume; }
    void setNume(string n) { nume = n; }
};

class Carte {
protected:
    int cod;
    string titlu;
    int an;

public:
    Carte() : cod(0), titlu("Carte"), an(2020) {}

    Carte(int c, string t, int a) : cod(c), titlu(t), an(a) {
        if (a < 0)
            throw Exceptie("An invalid!");
    }

    virtual void afisare() {
        cout << "\nCod: " << cod;
        cout << "\nTitlu: " << titlu;
        cout << "\nAn: " << an;
    }

    virtual float calculeazaPret() = 0;
    virtual ~Carte() {}
};

class CarteDigitala : public Carte {
private:
    float pret;
    string format;
    Autor autor;

public:
    CarteDigitala() : Carte(), pret(30), format("PDF") {}

    CarteDigitala(int c, string t, int a, float p,
        string f, string nume)
        : Carte(c, t, a), pret(p), format(f), autor(nume) {
        if (p <= 0)
            throw Exceptie("Pret invalid!");
    }

    void afisare() override {
        Carte::afisare();
        cout << "\nPret: " << pret;
        cout << "\nFormat: " << format;
        cout << "\nAutor: " << autor.getNume();
    }

    float calculeazaPret() override {
        return pret * 0.9;
    }

    // Operator atribuire
    CarteDigitala& operator=(const CarteDigitala& c) {
        if (this != &c) {
            cod = c.cod;
            titlu = c.titlu;
            an = c.an;
            pret = c.pret;
            format = c.format;
            autor = c.autor;
        }
        return *this;
    }

    // Scriere in fisier
    friend ofstream& operator<<(ofstream& f, const CarteDigitala& c) {
        f << c.cod << " " << c.titlu << " " << c.an << " "
            << c.pret << " " << c.format << " "
            << c.autor.getNume() << endl;
        return f;
    }

    // Citire din fisier
    friend ifstream& operator>>(ifstream& f, CarteDigitala& c) {
        int cod, an;
        string titlu, format, autor;
        float pret;

        if (f >> cod >> titlu >> an >> pret >> format >> autor)
            c = CarteDigitala(cod, titlu, an, pret, format, autor);

        return f;
    }
};

// Interfata template
template<class T>
class OperatiiInterface {
public:
    virtual T patrat(T x) = 0;
    virtual T triplu(T x) = 0;
    virtual ~OperatiiInterface() {}
};

template<class T>
class Operatii : public OperatiiInterface<T> {
public:
    T patrat(T x) override {
        return x * x;
    }

    T triplu(T x) override {
        return x * 3;
    }
};

int main() {
    try {
        CarteDigitala c1(1, "Poveste", 2022, 50, "PDF", "Ion Popescu");
        CarteDigitala c2(2, "Roman", 2020, 40, "EPUB", "Ana Ionescu");

        // Scriere in fisier
        ofstream fout("carti.txt");
        if (!fout)
            throw Exceptie("Eroare fisier!");

        fout << c1 << c2;
        fout.close();

        // Citire din fisier
        ifstream fin("carti.txt");
        if (!fin)
            throw Exceptie("Eroare citire!");

        CarteDigitala c;

        while (fin >> c) {
            c.afisare();
            cout << "\nPret redus: " << c.calculeazaPret() << "\n";
        }

        fin.close();

        // Operatii template
        Operatii<int> op;
        cout << "\nPatrat: " << op.patrat(5);
        cout << "\nTriplu: " << op.triplu(5);

        Operatii<double> op2;
        cout << "\nPatrat: " << op2.patrat(2.5);
        cout << "\nTriplu: " << op2.triplu(2.5);
    }
    catch (const exception& e) {
        cout << "\nEroare: " << e.what();
    }

    return 0;
}
