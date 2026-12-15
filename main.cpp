#include <iostream>
#include <string>
using namespace std;

class Produs
{
protected:
    string denumire;
    double pret;
    int stoc;

public:
    Produs(string d, double p, int s)
    {
        denumire = d;
        pret = p;
        stoc = s;
    }

    virtual void afisare()
    {
        cout << denumire << " " << pret
             << " lei, stoc: " << stoc << endl;
    }
};

class ProdusAlimentar : public Produs
{
public:
    ProdusAlimentar(string d, double p, int s)
        : Produs(d, p, s)
    {
    }

    void afisare()
    {
        cout << "Aliment: ";
        Produs::afisare();
    }
};

class ProdusElectronic : public Produs
{
public:
    ProdusElectronic(string d, double p, int s)
        : Produs(d, p, s)
    {
    }

    void afisare()
    {
        cout << "Electronic: ";
        Produs::afisare();
    }
};

int main()
{
    ProdusAlimentar p1("Lapte", 7.5, 20);
    ProdusElectronic p2("Telefon", 1500, 5);

    p1.afisare();
    p2.afisare();

    return 0;
}
