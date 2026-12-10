
#include <iostream>
#include <string>
#include <fstream>
#include <exception>

using namespace std;

class ExceptieCustom : public exception {
private:
    string mesaj;

public:
    ExceptieCustom(const char* m) : mesaj(m) {}

    const char* what() const noexcept override {
        return mesaj.c_str();
    }
};

class Organizator {
private:
    string nume, tara;

public:
    Organizator(string n = "N/A", string t = "RO") : nume(n), tara(t) {}

    string getNume() const { return nume; }
    string getTara() const { return tara; }

    void setNume(string n) { nume = n; }
    void setTara(string t) { tara = t; }
};

class Eveniment {
protected:
    int id;
    string denumire;
    float pretBilet;

public:
    Eveniment() : id(0), denumire("Concert"), pretBilet(100) {}

    Eveniment(int i, string d, float p) : id(i), denumire(d), pretBilet(p) {
        if (p <= 0)
            throw ExceptieCustom("Pret invalid!");
    }

    virtual void afisare() {
        cout << "\nID: " << id;
        cout << "\nDenumire: " << denumire;
        cout << "\nPret: " << pretBilet << " lei";
    }

    virtual int getNrParticipanti() = 0;
    virtual ~Eveniment() {}
};

class EvenimentOnline : public Eveniment {
private:
    string platforma;
    int nrParticipanti;
    float durata;
    Organizator organizator;

public:
    static const int NR_MINIM_PARTICIPANTI = 1;

    EvenimentOnline() : Eveniment(), platforma("Zoom"),
        nrParticipanti(10), durata(2) {
    }

    EvenimentOnline(int i, string d, float p, string pl, int nr,
        float dur, string nume, string tara)
        : Eveniment(i, d, p), platforma(pl), nrParticipanti(nr),
        durata(dur), organizator(nume, tara) {

        if (nr < NR_MINIM_PARTICIPANTI)
            throw ExceptieCustom("Numar invalid de participanti!");
    }

    void afisare() override {
        Eveniment::afisare();
        cout << "\nPlatforma: " << platforma;
        cout << "\nParticipanti: " << nrParticipanti;
        cout << "\nDurata: " << durata << " ore";
        cout << "\nOrganizator: " << organizator.getNume();
        cout << "\nTara: " << organizator.getTara();
    }

    int getNrParticipanti() override {
        return nrParticipanti;
    }

    // Operator de atribuire
    EvenimentOnline& operator=(const EvenimentOnline& e) {
        if (this != &e) {
            id = e.id;
            denumire = e.denumire;
            pretBilet = e.pretBilet;
            platforma = e.platforma;
            nrParticipanti = e.nrParticipanti;
            durata = e.durata;
            organizator = e.organizator;
        }
        return *this;
    }

    // Scriere in fisier
    friend ofstream& operator<<(ofstream& f, const EvenimentOnline& e) {
        f << e.id << " " << e.denumire << " " << e.pretBilet << " "
            << e.platforma << " " << e.nrParticipanti << " " << e.durata
            << " " << e.organizator.getNume() << " "
            << e.organizator.getTara() << endl;
        return f;
    }

    // Citire din fisier
    friend ifstream& operator>>(ifstream& f, EvenimentOnline& e) {
        int id, nr;
        string denumire, platforma, nume, tara;
        float pret, durata;

        if (f >> id >> denumire >> pret >> platforma >> nr
            >> durata >> nume >> tara) {
            e = EvenimentOnline(id, denumire, pret, platforma,
                nr, durata, nume, tara);
        }
        return f;
    }
};

// Interfata template
template<class T, class Q>
class StatisticiInterface {
public:
    virtual T maxim(T a, Q b) = 0;
    virtual T minim(T a, Q b) = 0;
    virtual T calculeazaMedie(T a, T b) = 0;
    virtual T diferenta(T a, T b) = 0;
    virtual ~StatisticiInterface() {}
};

template<class T, class Q>
class Statistici : public StatisticiInterface<T, Q> {
public:
    T maxim(T a, Q b) override {
        return a > b ? a : static_cast<T>(b);
    }

    T minim(T a, Q b) override {
        return a < b ? a : static_cast<T>(b);
    }

    T calculeazaMedie(T a, T b) override {
        return static_cast<T>((a + b) / 2.0);
    }

    T diferenta(T a, T b) override {
        return a > b ? a - b : b - a;
    }
};

int main() {
    try {
        // Test exceptie
        try {
            EvenimentOnline test(1, "Webinar", 0, "Zoom",
                50, 2, "EventCo", "Romania");
        }
        catch (const ExceptieCustom& e) {
            cout << e.what() << endl;
        }

        EvenimentOnline e1(1, "Webinar", 100, "Zoom",
            50, 2, "EventCo", "Romania");

        EvenimentOnline e2(2, "Workshop", 150, "Teams",
            30, 3, "TechEvents", "Germania");

        EvenimentOnline e3(3, "Training", 200, "Meet",
            40, 4, "LearnCo", "Franta");

        // Scriere in fisier
        ofstream fout("evenimente.txt");

        if (!fout.is_open())
            throw ExceptieCustom("Eroare la deschiderea fisierului!");

        fout << e1 << e2 << e3;
        fout.close();

        // Citire din fisier
        ifstream fin("evenimente.txt");

        if (!fin.is_open())
            throw ExceptieCustom("Eroare la citirea fisierului!");

        EvenimentOnline e;

        while (fin >> e) {
            e.afisare();
            cout << "\n";
        }

        fin.close();

        // Operatii cu int
        Statistici<int, int> s1;
        cout << "\nMaxim: " << s1.maxim(10, 20);
        cout << "\nMinim: " << s1.minim(10, 20);
        cout << "\nMedie: " << s1.calculeazaMedie(10, 20);
        cout << "\nDiferenta: " << s1.diferenta(10, 20);

        // Operatii cu double
        Statistici<double, double> s2;
        cout << "\n\nMaxim: " << s2.maxim(5.5, 8.5);
        cout << "\nMinim: " << s2.minim(5.5, 8.5);
        cout << "\nMedie: " << s2.calculeazaMedie(5.5, 8.5);
        cout << "\nDiferenta: " << s2.diferenta(5.5, 8.5);

        // Tipuri diferite
        Statistici<double, int> s3;
        cout << "\n\nMaxim: " << s3.maxim(4.5, 7);
        cout << "\nMinim: " << s3.minim(4.5, 7);
    }
    catch (const exception& e) {
        cout << "\nEroare: " << e.what();
    }

    return 0;
}
