//
//#define _CRT_SECURE_NO_WARNINGS
//
//#include <iostream>
//#include <string>
//#include <cstring>
//
//using namespace std;
//
//class Farmacie
//{
//private:
//    char* denumire;
//    char* adresa;
//    int nrMedicamente;
//    double valoareStoc;
//    float suprafata;
//
//public:
//
//    // Constructor fara parametri
//    Farmacie()
//    {
//        this->denumire = new char[strlen("Necunoscuta") + 1];
//        strcpy_s(this->denumire, strlen("Necunoscuta") + 1, "Necunoscuta");
//
//        this->adresa = new char[strlen("Necunoscuta") + 1];
//        strcpy_s(this->adresa, strlen("Necunoscuta") + 1, "Necunoscuta");
//
//        this->nrMedicamente = 0;
//        this->valoareStoc = 0;
//        this->suprafata = 0;
//    }
//
//    // Constructor cu parametri
//    Farmacie(const char* denumire, const char* adresa,
//        int nrMedicamente, double valoareStoc, float suprafata)
//    {
//        this->denumire = new char[strlen(denumire) + 1];
//        strcpy_s(this->denumire, strlen(denumire) + 1, denumire);
//
//        this->adresa = new char[strlen(adresa) + 1];
//        strcpy_s(this->adresa, strlen(adresa) + 1, adresa);
//
//        this->nrMedicamente = nrMedicamente;
//        this->valoareStoc = valoareStoc;
//        this->suprafata = suprafata;
//    }
//
//    // Constructor de copiere
//    Farmacie(const Farmacie& f)
//    {
//        this->denumire = new char[strlen(f.denumire) + 1];
//        strcpy_s(this->denumire, strlen(f.denumire) + 1, f.denumire);
//
//        this->adresa = new char[strlen(f.adresa) + 1];
//        strcpy_s(this->adresa, strlen(f.adresa) + 1, f.adresa);
//
//        this->nrMedicamente = f.nrMedicamente;
//        this->valoareStoc = f.valoareStoc;
//        this->suprafata = f.suprafata;
//    }
//
//    // Metoda de afisare
//    void afisare()
//    {
//        cout << "Denumire farmacie: " << this->denumire << endl;
//        cout << "Adresa: " << this->adresa << endl;
//        cout << "Numar medicamente: " << this->nrMedicamente << endl;
//        cout << "Valoare stoc: " << this->valoareStoc << " lei" << endl;
//        cout << "Suprafata: " << this->suprafata << " mp" << endl;
//        cout << "-----------------------------" << endl;
//    }
//
//    // Destructor
//    ~Farmacie()
//    {
//        delete[] this->denumire;
//        delete[] this->adresa;
//    }
//};
//
//int main()
//{
//    // Constructor fara parametri
//    Farmacie f1;
//
//    // Constructor cu parametri
//    Farmacie f2("Catena", "Strada Mihai Eminescu nr. 10",
//        3500, 125000.75, 85.5f);
//
//    // Constructor de copiere
//    Farmacie f3(f2);
//
//    cout << "FARMACIA 1:" << endl;
//    f1.afisare();
//
//    cout << "FARMACIA 2:" << endl;
//    f2.afisare();
//
//    cout << "FARMACIA 3 - COPIATA:" << endl;
//    f3.afisare();
//
//    return 0;
//}
