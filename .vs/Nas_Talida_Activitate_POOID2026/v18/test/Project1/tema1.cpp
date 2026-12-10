//
//#define _CRT_SECURE_NO_WARNINGS
//
//#include <iostream>
//#include <string>
//#include <cstring>
//
//using namespace std;
//
//class Magazin
//{
//private:
//    string denumire;
//    char* adresa;
//    int nrAngajati;
//    double cifraAfaceri;
//
//public:
//
//    // Constructor implicit
//    Magazin()
//    {
//        denumire = "Necunoscut";
//
//        adresa = new char[strlen("Necunoscuta") + 1];
//        strcpy_s(adresa, strlen("Necunoscuta") + 1, "Necunoscuta");
//
//        nrAngajati = 0;
//        cifraAfaceri = 0;
//    }
//
//    // Constructor cu parametri
//    Magazin(string denumire, const char* adresa, int nrAngajati, double cifraAfaceri)
//    {
//        this->denumire = denumire;
//
//        this->adresa = new char[strlen(adresa) + 1];
//        strcpy_s(this->adresa, strlen(adresa) + 1, adresa);
//
//        this->nrAngajati = nrAngajati;
//        this->cifraAfaceri = cifraAfaceri;
//    }
//
//    // Constructor de copiere
//    Magazin(const Magazin& m)
//    {
//        denumire = m.denumire;
//
//        adresa = new char[strlen(m.adresa) + 1];
//        strcpy_s(adresa, strlen(m.adresa) + 1, m.adresa);
//
//        nrAngajati = m.nrAngajati;
//        cifraAfaceri = m.cifraAfaceri;
//    }
//
//    // Metoda de afisare
//    void afisare()
//    {
//        cout << "Denumire magazin: " << denumire << endl;
//        cout << "Adresa: " << adresa << endl;
//        cout << "Numar angajati: " << nrAngajati << endl;
//        cout << "Cifra de afaceri: " << cifraAfaceri << endl;
//        cout << "--------------------------" << endl;
//    }
//
//    // Destructor
//    ~Magazin()
//    {
//        delete[] adresa;
//    }
//};
//
//int main()
//{
//    // Obiect creat cu constructorul implicit
//    Magazin m1;
//
//    // Obiect creat cu constructorul cu parametri
//    Magazin m2("Lidl", "Strada Unirii nr. 10", 25, 150000);
//
//    // Obiect creat cu constructorul de copiere
//    Magazin m3(m2);
//
//    cout << "MAGAZINUL 1:" << endl;
//    m1.afisare();
//
//    cout << "MAGAZINUL 2:" << endl;
//    m2.afisare();
//
//    cout << "MAGAZINUL 3:" << endl;
//    m3.afisare();
//
//    return 0;
//}
