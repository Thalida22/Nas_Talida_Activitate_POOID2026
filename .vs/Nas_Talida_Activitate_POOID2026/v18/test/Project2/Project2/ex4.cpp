//
//#include <iostream>
//#include <string>
//#include <fstream>
//#include <set>
//#include <map>
//#include <stack>
//#include <exception>
//
//using namespace std;
//
//class Exceptie : public exception {
//private:
//    string mesaj;
//
//public:
//    Exceptie(const char* mesaj) : mesaj(mesaj) {}
//
//    const char* what() const noexcept override {
//        return mesaj.c_str();
//    }
//};
//
//class Client {
//private:
//    string nume;
//    string oras;
//
//public:
//    Client(string nume = "Necunoscut", string oras = "Bucuresti")
//        : nume(nume), oras(oras) {
//    }
//
//    string getNume() const {
//        return nume;
//    }
//
//    string getOras() const {
//        return oras;
//    }
//
//    void setNume(string nume) {
//        this->nume = nume;
//    }
//
//    void setOras(string oras) {
//        this->oras = oras;
//    }
//};
//
//class Rezervare {
//protected:
//    int id;
//    string destinatie;
//    int nopti;
//
//public:
//    static const int NOPTI_MINIME;
//
//    Rezervare() : id(0), destinatie("N/A"), nopti(1) {}
//
//    Rezervare(int id, string destinatie, int nopti)
//        : id(id), destinatie(destinatie), nopti(nopti) {
//        if (nopti < NOPTI_MINIME)
//            throw Exceptie("Numar invalid de nopti!");
//    }
//
//    virtual void afisare() {
//        cout << "\nId: " << id;
//        cout << "\nDestinatie: " << destinatie;
//        cout << "\nNopti: " << nopti;
//    }
//
//    virtual float calculCost() const = 0;
//
//    virtual ~Rezervare() {}
//};
//
//const int Rezervare::NOPTI_MINIME = 1;
//
//class RezervarePremium : public Rezervare {
//private:
//    float pretNoapte;
//    Client client;
//
//public:
//    RezervarePremium()
//        : Rezervare(), pretNoapte(100), client() {
//    }
//
//    RezervarePremium(int id, string destinatie, int nopti,
//        float pret, string numeClient, string orasClient)
//        : Rezervare(id, destinatie, nopti),
//        pretNoapte(pret), client(numeClient, orasClient) {
//        if (pret <= 0)
//            throw Exceptie("Pret invalid!");
//    }
//
//    void afisare() override {
//        Rezervare::afisare();
//        cout << "\nPret/noapte: " << pretNoapte;
//        cout << "\nClient: " << client.getNume();
//        cout << "\nOras: " << client.getOras();
//    }
//
//    float calculCost() const override {
//        return nopti * pretNoapte;
//    }
//
//    RezervarePremium& operator=(const RezervarePremium& r) {
//        if (this != &r) {
//            id = r.id;
//            destinatie = r.destinatie;
//            nopti = r.nopti;
//            pretNoapte = r.pretNoapte;
//            client.setNume(r.client.getNume());
//            client.setOras(r.client.getOras());
//        }
//        return *this;
//    }
//
//    bool operator<(const RezervarePremium& r) const {
//        return nopti * pretNoapte < r.nopti * r.pretNoapte;
//    }
//
//    void serializare(ofstream& fout) const {
//        fout.write(reinterpret_cast<const char*>(&id), sizeof(id));
//
//        int n = destinatie.size();
//        fout.write(reinterpret_cast<const char*>(&n), sizeof(n));
//        fout.write(destinatie.c_str(), n);
//
//        fout.write(reinterpret_cast<const char*>(&nopti), sizeof(nopti));
//        fout.write(reinterpret_cast<const char*>(&pretNoapte), sizeof(pretNoapte));
//
//        string nume = client.getNume();
//        n = nume.size();
//        fout.write(reinterpret_cast<const char*>(&n), sizeof(n));
//        fout.write(nume.c_str(), n);
//
//        string oras = client.getOras();
//        n = oras.size();
//        fout.write(reinterpret_cast<const char*>(&n), sizeof(n));
//        fout.write(oras.c_str(), n);
//    }
//
//    void deserializare(ifstream& fin) {
//        int id, nopti, n;
//        float pret;
//        string destinatie, nume, oras;
//
//        fin.read(reinterpret_cast<char*>(&id), sizeof(id));
//        if (!fin) return;
//
//        fin.read(reinterpret_cast<char*>(&n), sizeof(n));
//        if (!fin || n < 0 || n > 10000) {
//            fin.setstate(ios::failbit);
//            return;
//        }
//
//        destinatie.resize(n);
//        if (n > 0)
//            fin.read(&destinatie[0], n);
//
//        fin.read(reinterpret_cast<char*>(&nopti), sizeof(nopti));
//        fin.read(reinterpret_cast<char*>(&pret), sizeof(pret));
//
//        fin.read(reinterpret_cast<char*>(&n), sizeof(n));
//        if (!fin || n < 0 || n > 10000) {
//            fin.setstate(ios::failbit);
//            return;
//        }
//
//        nume.resize(n);
//        if (n > 0)
//            fin.read(&nume[0], n);
//
//        fin.read(reinterpret_cast<char*>(&n), sizeof(n));
//        if (!fin || n < 0 || n > 10000) {
//            fin.setstate(ios::failbit);
//            return;
//        }
//
//        oras.resize(n);
//        if (n > 0)
//            fin.read(&oras[0], n);
//
//        if (fin) {
//            RezervarePremium copie(id, destinatie, nopti,
//                pret, nume, oras);
//            *this = copie;
//        }
//    }
//};
//
//template<typename T>
//class Calculator {
//public:
//    T adunare(T a, T b) {
//        return a + b;
//    }
//
//    T inmultire(T a, T b) {
//        return a * b;
//    }
//
//    T impartire(T a, T b) {
//        if (b == 0)
//            throw Exceptie("Impartirea la zero!");
//        return a / b;
//    }
//};
//
//int main() {
//    try {
//        RezervarePremium r1(1, "Grecia", 5, 200, "Andrei", "Bucuresti");
//        RezervarePremium r2(2, "Italia", 7, 300, "Maria", "Cluj");
//        RezervarePremium r3(3, "Spania", 4, 250, "Elena", "Brasov");
//
//        cout << "=== Rezervari ===\n";
//
//        r1.afisare();
//        r2.afisare();
//        r3.afisare();
//
//        cout << "\n\n=== Fisier binar ===\n";
//
//        ofstream fout("rezervari.bin", ios::binary);
//        if (!fout.is_open())
//            throw Exceptie("Eroare la scriere!");
//
//        r1.serializare(fout);
//        r2.serializare(fout);
//        r3.serializare(fout);
//        fout.close();
//
//        ifstream fin("rezervari.bin", ios::binary);
//        if (!fin.is_open())
//            throw Exceptie("Eroare la citire!");
//
//        RezervarePremium citita;
//
//        while (true) {
//            citita.deserializare(fin);
//            if (!fin) break;
//
//            citita.afisare();
//            cout << endl;
//        }
//
//        fin.close();
//
//        cout << "\n=== Calculator template ===\n";
//
//        Calculator<int> calcInt;
//        cout << calcInt.adunare(10, 5) << endl;
//        cout << calcInt.inmultire(4, 3) << endl;
//
//        Calculator<double> calcDouble;
//        cout << calcDouble.impartire(10.0, 2.0) << endl;
//
//        cout << "\n=== Set ===\n";
//
//        set<int> numere;
//        numere.insert(30);
//        numere.insert(10);
//        numere.insert(20);
//
//        for (int x : numere)
//            cout << x << " ";
//
//        cout << "\n\n=== Set rezervari ===\n";
//
//        set<RezervarePremium> rezervari;
//        rezervari.insert(r1);
//        rezervari.insert(r2);
//        rezervari.insert(r3);
//
//        for (RezervarePremium r : rezervari) {
//            r.afisare();
//            cout << endl;
//        }
//
//        cout << "\n=== Map ===\n";
//
//        map<int, string> clienti;
//        clienti.insert(make_pair(101, "Andrei"));
//        clienti.insert(make_pair(102, "Maria"));
//
//        cout << clienti[101] << endl;
//        cout << clienti[102] << endl;
//
//        cout << "\n=== Stack ===\n";
//
//        stack<string> destinatii;
//        destinatii.push("Grecia");
//        destinatii.push("Italia");
//        destinatii.push("Spania");
//
//        while (!destinatii.empty()) {
//            cout << destinatii.top() << endl;
//            destinatii.pop();
//        }
//
//        cout << "\nCost rezervare 1: " << r1.calculCost();
//
//    }
//    catch (exception& e) {
//        cout << "\nEroare: " << e.what();
//    }
//
//    return 0;
//}
