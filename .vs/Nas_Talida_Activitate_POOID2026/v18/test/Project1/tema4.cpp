//
//#define _CRT_SECURE_NO_WARNINGS
//
//#include <iostream>
//#include <string>
//#include <exception>
//
//using namespace std;
//
//class ExceptieCustom : public exception
//{
//public:
//    ExceptieCustom(const char* mesaj) : exception(mesaj) {}
//};
//
//class Vehicul
//{
//private:
//    const int id;
//    string marca;
//    float pret;
//
//public:
//    static const float PRET_MINIM;
//
//    Vehicul() : id(0), marca("Necunoscuta"), pret(5000)
//    {
//    }
//
//    Vehicul(int idV, string marcaV, float pretV)
//        : id(idV), marca(marcaV), pret(pretV)
//    {
//        if (pret < PRET_MINIM)
//        {
//            throw ExceptieCustom("Pretul este prea mic!");
//        }
//    }
//
//    virtual void afisare()
//    {
//        cout << endl << "Id: " << id;
//        cout << endl << "Marca: " << marca;
//        cout << endl << "Pret: " << pret << " euro";
//    }
//
//    virtual string getTip() = 0;
//
//    virtual ~Vehicul()
//    {
//    }
//};
//
//const float Vehicul::PRET_MINIM = 1000;
//
//
//class Masina : public Vehicul
//{
//private:
//    int nrUsi;
//    int an;
//    float motor;
//
//public:
//
//    Masina() : Vehicul(), nrUsi(4), an(2020), motor(1.6)
//    {
//    }
//
//    Masina(int id, string marca, float pret,
//        int nrUsi, int an, float motor)
//        : Vehicul(id, marca, pret),
//        nrUsi(nrUsi), an(an), motor(motor)
//    {
//    }
//
//    void afisare() override
//    {
//        this->Vehicul::afisare();
//
//        cout << endl << "Numar usi: " << nrUsi;
//        cout << endl << "An fabricatie: " << an;
//        cout << endl << "Motor: " << motor << " L";
//    }
//
//    string getTip() override
//    {
//        return "Masina";
//    }
//};
//
//
//class CalculInterface
//{
//public:
//    virtual float calculeazaTaxa(float pret) = 0;
//    virtual float calculeazaPretFinal(float pret, float taxa) = 0;
//
//    virtual ~CalculInterface()
//    {
//    }
//};
//
//
//class Calcul : public CalculInterface
//{
//public:
//
//    float calculeazaTaxa(float pret) override
//    {
//        return pret * 0.02f;
//    }
//
//    float calculeazaPretFinal(float pret, float taxa) override
//    {
//        return pret + taxa;
//    }
//};
//
//
//int main()
//{
//    try
//    {
//        Masina m1(1, "BMW", 500, 4, 2022, 2.0);
//    }
//    catch (const ExceptieCustom& e)
//    {
//        cout << endl << e.what();
//    }
//
//    // Vector de masini
//    Vehicul* masini[3];
//
//    masini[0] = new Masina(1, "BMW", 25000, 4, 2022, 2.0);
//    masini[1] = new Masina(2, "Audi", 18000, 4, 2020, 1.8);
//    masini[2] = new Masina(3, "Mercedes", 35000, 4, 2023, 2.5);
//
//    for (int i = 0; i < 3; i++)
//    {
//        cout << endl << endl << "MASINA " << i + 1;
//
//        masini[i]->afisare();
//
//        cout << endl << "Tip: " << masini[i]->getTip();
//
//        delete masini[i];
//    }
//
//    // Calcul taxa
//    CalculInterface* calcul = new Calcul();
//
//    float pret = 25000;
//    float taxa = calcul->calculeazaTaxa(pret);
//
//    cout << endl << endl << "Taxa: " << taxa << " euro";
//
//    cout << endl << "Pret final: "
//        << calcul->calculeazaPretFinal(pret, taxa)
//        << " euro";
//
//    delete calcul;
//
//    return 0;
//}
