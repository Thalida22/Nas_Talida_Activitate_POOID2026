
#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <string>
#include <fstream>
#include <exception>

using namespace std;

class ExceptieCustom : public exception
{
public:
    ExceptieCustom(const char* mesaj) : exception(mesaj) {}
};


class Organizator
{
private:
    string nume;
    string tara;

public:
    Organizator(string nume = "N/A", string tara = "RO")
        : nume(nume), tara(tara)
    {
    }

    string getNume() const
    {
        return this->nume;
    }

    string getTara() const
    {
        return this->tara;
    }

    void setNume(string nume)
    {
        this->nume = nume;
    }

    void setTara(string tara)
    {
        this->tara = tara;
    }
};


class Eveniment
{
protected:
    int id;
    string denumire;
    float pretBilet;

public:

    Eveniment() : id(0), denumire("Concert"), pretBilet(100)
    {
    }

    Eveniment(int id, string denumire, float pretBilet)
        : id(id), denumire(denumire), pretBilet(pretBilet)
    {
        if (pretBilet <= 0)
        {
            throw ExceptieCustom("Pretul biletului nu este valid!");
        }
    }

    virtual void afisare()
    {
        cout << endl << "Id eveniment: " << this->id;
        cout << endl << "Denumire: " << this->denumire;
        cout << endl << "Pret bilet: " << this->pretBilet << " lei";
    }

    virtual int getNrParticipanti() = 0;

    virtual ~Eveniment()
    {
    }
};


class EvenimentOnline : public Eveniment
{
private:
    string platforma;
    int nrParticipanti;
    float durata;
    Organizator organizator;

public:
    static const int NR_MINIM_PARTICIPANTI;

    EvenimentOnline() : Eveniment(), platforma("Zoom"),
        nrParticipanti(10), durata(2), organizator()
    {
    }

    EvenimentOnline(int id, string denumire, float pretBilet,
        string platforma, int nrParticipanti, float durata,
        string numeOrganizator, string taraOrganizator)
        : Eveniment(id, denumire, pretBilet),
        platforma(platforma), nrParticipanti(nrParticipanti),
        durata(durata),
        organizator(numeOrganizator, taraOrganizator)
    {
        if (nrParticipanti < NR_MINIM_PARTICIPANTI)
        {
            throw ExceptieCustom("Numarul participantilor nu este valid!");
        }
    }

    void afisare() override
    {
        this->Eveniment::afisare();

        cout << endl << "Platforma: " << this->platforma;
        cout << endl << "Numar participanti: " << this->nrParticipanti;
        cout << endl << "Durata: " << this->durata << " ore";
        cout << endl << "Organizator: " << this->organizator.getNume();
        cout << endl << "Tara: " << this->organizator.getTara();
    }

    int getNrParticipanti() override
    {
        return this->nrParticipanti;
    }

    EvenimentOnline& operator=(const EvenimentOnline& altul)
    {
        if (this != &altul)
        {
            this->id = altul.id;
            this->denumire = altul.denumire;
            this->pretBilet = altul.pretBilet;
            this->platforma = altul.platforma;
            this->nrParticipanti = altul.nrParticipanti;
            this->durata = altul.durata;
            this->organizator.setNume(altul.organizator.getNume());
            this->organizator.setTara(altul.organizator.getTara());
        }

        return *this;
    }

    friend ofstream& operator<<(ofstream& fout, const EvenimentOnline& e)
    {
        fout << e.id << " " << e.denumire << " " << e.pretBilet
            << " " << e.platforma << " " << e.nrParticipanti
            << " " << e.durata << " " << e.organizator.getNume()
            << " " << e.organizator.getTara() << endl;

        return fout;
    }

    friend ifstream& operator>>(ifstream& fin, EvenimentOnline& e)
    {
        int id;
        string denumire;
        float pretBilet;
        string platforma;
        int nrParticipanti;
        float durata;
        string numeOrganizator;
        string taraOrganizator;

        if (fin >> id >> denumire >> pretBilet >> platforma
            >> nrParticipanti >> durata >> numeOrganizator
            >> taraOrganizator)
        {
            EvenimentOnline copie(id, denumire, pretBilet,
                platforma, nrParticipanti, durata,
                numeOrganizator, taraOrganizator);

            e = copie;
        }

        return fin;
    }
};

const int EvenimentOnline::NR_MINIM_PARTICIPANTI = 1;


// Interfata template
template<typename T, typename Q>
class StatisticiInterface
{
public:
    virtual T maxim(T a, Q b) = 0;
    virtual T minim(T a, Q b) = 0;
    virtual T calculeazaMedie(T a, T b) = 0;
    virtual T diferenta(T a, T b) = 0;

    virtual ~StatisticiInterface()
    {
    }
};


template<typename T, typename Q>
class Statistici : public StatisticiInterface<T, Q>
{
public:

    T maxim(T a, Q b)
    {
        return a > b ? a : static_cast<T>(b);
    }

    T minim(T a, Q b)
    {
        return a < b ? a : static_cast<T>(b);
    }

    T calculeazaMedie(T a, T b)
    {
        return static_cast<T>((a + b) / 2.0);
    }

    T diferenta(T a, T b)
    {
        return a > b ? a - b : b - a;
    }
};


int main()
{
    try
    {
        EvenimentOnline e1(1, "Webinar", 0, "Zoom",
            50, 2, "EventCo", "Romania");
    }
    catch (const ExceptieCustom& e)
    {
        cout << endl << e.what();
    }

    EvenimentOnline e1(1, "Webinar", 100, "Zoom",
        50, 2, "EventCo", "Romania");

    EvenimentOnline e2(2, "Workshop", 150, "Teams",
        30, 3, "TechEvents", "Germania");

    EvenimentOnline e3(3, "Training", 200, "GoogleMeet",
        40, 4, "LearnCo", "Franta");

    ofstream fout("evenimente.txt");

    if (!fout.is_open())
    {
        throw ExceptieCustom("Nu s-a putut deschide fisierul pentru scriere!");
    }

    fout << e1 << e2 << e3;
    fout.close();

    ifstream fin("evenimente.txt");

    if (!fin.is_open())
    {
        throw ExceptieCustom("Nu s-a putut deschide fisierul pentru citire!");
    }

    EvenimentOnline evenimentCitit;

    cout << endl << endl << "Evenimente citite din fisier:";

    while (fin >> evenimentCitit)
    {
        evenimentCitit.afisare();
        cout << endl;
    }

    fin.close();

    // Operatii cu numere intregi
    StatisticiInterface<int, int>* statisticiInt =
        new Statistici<int, int>();

    cout << endl << endl << "Maxim: "
        << statisticiInt->maxim(10, 20);

    cout << endl << "Minim: "
        << statisticiInt->minim(10, 20);

    cout << endl << "Medie: "
        << statisticiInt->calculeazaMedie(10, 20);

    cout << endl << "Diferenta: "
        << statisticiInt->diferenta(10, 20);

    delete statisticiInt;


    // Operatii cu numere reale
    StatisticiInterface<double, double>* statisticiDouble =
        new Statistici<double, double>();

    cout << endl << endl << "Maxim: "
        << statisticiDouble->maxim(5.5, 8.5);

    cout << endl << "Minim: "
        << statisticiDouble->minim(5.5, 8.5);

    cout << endl << "Medie: "
        << statisticiDouble->calculeazaMedie(5.5, 8.5);

    cout << endl << "Diferenta: "
        << statisticiDouble->diferenta(5.5, 8.5);

    delete statisticiDouble;


    // Operatii cu tipuri diferite
    StatisticiInterface<double, int>* statisticiMixte =
        new Statistici<double, int>();

    cout << endl << endl << "Maxim: "
        << statisticiMixte->maxim(4.5, 7);

    cout << endl << "Minim: "
        << statisticiMixte->minim(4.5, 7);

    delete statisticiMixte;

    return 0;
}
