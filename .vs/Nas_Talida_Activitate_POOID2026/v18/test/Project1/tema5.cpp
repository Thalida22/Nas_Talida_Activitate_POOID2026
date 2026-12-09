
#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <string>
#include <exception>

using namespace std;

class ExceptieCustom : public exception
{
public:
    ExceptieCustom(const char* mesaj) : exception(mesaj) {}
};

class Angajat
{
private:
    const int id;
    string nume;
    float salariu;

public:
    static const int BONUS_PROIECT;

    Angajat() : id(0), nume("Necunoscut"), salariu(3000)
    {
    }

    Angajat(int idA, string numeA, float salariuA)
        : id(idA), nume(numeA), salariu(salariuA)
    {
        if (salariu <= 0)
        {
            throw ExceptieCustom("Salariul nu este valid!");
        }
    }

    virtual void afisare()
    {
        cout << endl << "Id angajat: " << id;
        cout << endl << "Nume: " << nume;
        cout << endl << "Salariu: " << salariu << " lei";
    }

    virtual string getFunctie() = 0;

    virtual ~Angajat()
    {
    }
};

const int Angajat::BONUS_PROIECT = 200;


class Programator : public Angajat
{
private:
    string limbaj;
    int experienta;
    int nrProiecte;

public:

    Programator() : Angajat(), limbaj("C++"), experienta(2), nrProiecte(3)
    {
    }

    Programator(int id, string nume, float salariu,
        string limbaj, int experienta, int nrProiecte)
        : Angajat(id, nume, salariu),
        limbaj(limbaj), experienta(experienta), nrProiecte(nrProiecte)
    {
    }

    void afisare() override
    {
        this->Angajat::afisare();

        cout << endl << "Limbaj programare: " << limbaj;
        cout << endl << "Experienta: " << experienta << " ani";
        cout << endl << "Numar proiecte: " << nrProiecte;
    }

    string getFunctie() override
    {
        return "Programator";
    }
};


class CalculInterface
{
public:
    virtual float calculeazaBonus(int nrProiecte) = 0;
    virtual float calculeazaSalariuFinal(float salariu, float bonus) = 0;

    virtual ~CalculInterface()
    {
    }
};


class Calcul : public CalculInterface
{
public:

    float calculeazaBonus(int nrProiecte) override
    {
        return nrProiecte * Angajat::BONUS_PROIECT;
    }

    float calculeazaSalariuFinal(float salariu, float bonus) override
    {
        return salariu + bonus;
    }
};


int main()
{
    try
    {
        Programator p1(1, "Andrei", -500, "C++", 3, 4);
    }
    catch (const ExceptieCustom& e)
    {
        cout << endl << e.what();
    }

    // Vector de angajati
    Angajat* angajati[3];

    angajati[0] = new Programator(1, "Andrei",
        7000, "C++", 3, 4);

    angajati[1] = new Programator(2, "Maria",
        8500, "Java", 5, 6);

    angajati[2] = new Programator(3, "Alex",
        6000, "Python", 2, 3);

    for (int i = 0; i < 3; i++)
    {
        cout << endl << endl << "ANGAJATUL " << i + 1;

        angajati[i]->afisare();

        cout << endl << "Functie: " << angajati[i]->getFunctie();

        delete angajati[i];
    }

    // Calcul bonus
    CalculInterface* calcul = new Calcul();

    float salariu = 7000;
    int nrProiecte = 4;

    float bonus = calcul->calculeazaBonus(nrProiecte);

    cout << endl << endl << "Bonus: " << bonus << " lei";

    cout << endl << "Salariu final: "
        << calcul->calculeazaSalariuFinal(salariu, bonus)
        << " lei";

    delete calcul;

    return 0;
}
