//
//#define _CRT_SECURE_NO_WARNINGS
//
//#include <iostream>
//#include <string>
//#include <exception>
//
//using namespace std;
//
//// Clasa pentru exceptii personalizate
//class ExceptieCustom : public exception
//{
//public:
//    ExceptieCustom(const char* mesaj) : exception(mesaj) {}
//};
//
//// Clasa de baza
//class Imobil
//{
//private:
//    const int id;
//    string adresa;
//    float pret;
//
//public:
//    static const float PRET_MINIM;
//
//    // Constructor fara parametri
//    Imobil() : id(0), adresa("Necunoscuta"), pret(50000)
//    {
//    }
//
//    // Constructor cu parametri
//    Imobil(int idI, string adresaI, float pretI)
//        : id(idI), adresa(adresaI), pret(pretI)
//    {
//        if (pret < PRET_MINIM)
//        {
//            throw ExceptieCustom("Pretul imobilului este prea mic!");
//        }
//    }
//
//    // Metoda virtuala de afisare
//    virtual void afisare()
//    {
//        cout << endl << "Id imobil: " << this->id;
//        cout << endl << "Adresa: " << this->adresa;
//        cout << endl << "Pret: " << this->pret << " euro";
//    }
//
//    virtual string getTipImobil() = 0;
//
//    virtual ~Imobil()
//    {
//    }
//};
//
//// Initializare atribut static
//const float Imobil::PRET_MINIM = 10000;
//
//
//// Clasa derivata
//class Apartament : public Imobil
//{
//private:
//    int nrCamere;
//    float suprafata;
//    float procentReducere;
//
//public:
//
//    // Constructor fara parametri
//    Apartament() : Imobil(), nrCamere(2), suprafata(50), procentReducere(5)
//    {
//    }
//
//    // Constructor cu parametri
//    Apartament(int id, string adresa, float pret,
//        int nrCamere, float suprafata, float procentReducere)
//        : Imobil(id, adresa, pret),
//        nrCamere(nrCamere),
//        suprafata(suprafata),
//        procentReducere(procentReducere)
//    {
//    }
//
//    // Metoda de afisare
//    void afisare() override
//    {
//        this->Imobil::afisare();
//
//        cout << endl << "Numar camere: " << this->nrCamere;
//        cout << endl << "Suprafata: " << this->suprafata << " mp";
//        cout << endl << "Procent reducere: " << this->procentReducere << "%";
//    }
//
//    // Metoda virtuala
//    string getTipImobil() override
//    {
//        return "Apartament";
//    }
//};
//
//
//// Interfata
//class CalculInterface
//{
//public:
//    virtual float calculeazaComision(float pret) = 0;
//    virtual float calculeazaPretFinal(float pret, float comision) = 0;
//
//    virtual ~CalculInterface()
//    {
//    }
//};
//
//
//// Clasa care implementeaza interfata
//class CalculImobiliar : public CalculInterface
//{
//public:
//
//    float calculeazaComision(float pret) override
//    {
//        return pret * 0.03f;
//    }
//
//    float calculeazaPretFinal(float pret, float comision) override
//    {
//        return pret + comision;
//    }
//};
//
//
//int main()
//{
//    // Tratarea exceptiilor
//    try
//    {
//        Apartament a1(1, "Bucuresti, Strada Unirii", 5,
//            3, 75, 10);
//    }
//    catch (const ExceptieCustom& e)
//    {
//        cout << endl << e.what();
//    }
//
//    // Vector de pointeri la clasa de baza
//    Imobil* vectorImobile[3];
//
//    vectorImobile[0] = new Apartament(1, "Bucuresti, Piata Romana",
//        85000, 3, 75, 10);
//
//    vectorImobile[1] = new Apartament(2, "Bucuresti, Militari",
//        65000, 2, 55, 5);
//
//    vectorImobile[2] = new Apartament(3, "Bucuresti, Drumul Taberei",
//        95000, 4, 90, 8);
//
//    // Parcurgerea vectorului
//    for (int i = 0; i < 3; i++)
//    {
//        cout << endl << endl << "IMOBILUL " << i + 1;
//
//        vectorImobile[i]->afisare();
//
//        cout << endl << "Tip imobil: "
//            << vectorImobile[i]->getTipImobil();
//
//        delete vectorImobile[i];
//    }
//
//    // Utilizarea interfetei
//    CalculInterface* calcul = new CalculImobiliar();
//
//    float pret = 85000;
//
//    float comision = calcul->calculeazaComision(pret);
//
//    cout << endl << endl << "Comision agentie: "
//        << comision << " euro";
//
//    cout << endl << "Pret final: "
//        << calcul->calculeazaPretFinal(pret, comision)
//        << " euro";
//
//    delete calcul;
//
//    return 0;
//}
